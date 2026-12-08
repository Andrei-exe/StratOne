//
// Created by Andrei on 30-Oct-26.
//

#include "Loader.h"
#include "Exceptions.h"
#include <csv.hpp>
#include <filesystem>
#include <algorithm>
#include <chrono>
#include <date.h>
#include <sstream>

#include "RedFlag.h"
#include "SafetyCarPeriod.h"
#include "TrackLimitsDeletion.h"
#include "BlueFlag.h"

namespace {
    double columnValueOrZero(const csv::CSVRow &row, const std::string &column) {
        if (row[column].is_null()) {
            return 0.0;
        }
        return row[column].get<double>();
    }

    std::chrono::sys_time<std::chrono::microseconds> columnTimestamp(const csv::CSVRow &row, const std::string &column) {
        const std::string text = row[column].get<std::string>();
        if (text.empty()) {
            return {};
        }
        std::istringstream input(text);
        std::chrono::sys_time<std::chrono::microseconds> timestamp{};
        date::from_stream(input, "%F %T%Ez", timestamp);
        if (input.fail()) {
            throw InvalidDataError("cannot parse timestamp " + text + " in column " + column);
        }
        return timestamp;
    }

    csv::CSVReader csvReader(const std::string& filePath, const std::vector<std::string>& columnNames) {
        if (!std::filesystem::exists(filePath)) {
            throw MissingDataError(filePath, "file not found");
        }
        csv::CSVReader reader(filePath);
        for (const auto& column : columnNames) {
            if (reader.index_of(column) == csv::CSV_NOT_FOUND) {
                throw MissingDataError(filePath, "column " + column);
            }
        }
        return reader;
    }

    int findCarNumber(const std::string& message) {
        auto pos = message.find("CAR ");
        if (pos == std::string::npos) {
             return 0;
        }
        return std::stoi(message.substr(pos + 4)); // 4 is the length of "CAR "; stoi stops at the first non-int character
    }

    int findDeletedLapNumber(const std::string& message) {
        auto pos = message.rfind(" LAP ");
        if (pos == std::string::npos) {
            return 0;
        }
        return std::stoi(message.substr(pos + 5)); // 5 is the length of " LAP "; stoi stops at the first non-int character
    }
}

Loader::Loader(const std::string &rootFolder_) :
    rootFolder(rootFolder_) {}

std::string Loader::sessionFolder(const std::string &event, const std::string &sessionType) const {
    return rootFolder + "/" + event + "/" + sessionType;
}

void Loader::readDrivers(Session &session, const std::string& folder) const {
    std::string driversFile = folder + "/drivers.csv";
    auto reader = csvReader(driversFile, {"driver_number", "name_acronym", "full_name", "team_name"});
    for (const auto& row : reader) {
        int number = row["driver_number"].get<int>();
        std::string acronym = row["name_acronym"].get<std::string>();
        std::string fullName = row["full_name"].get<std::string>();
        std::string team = row["team_name"].get<std::string>();
        session.addDriver(number, Driver(number, acronym, fullName, team));
    }
}

void Loader::readStints(Session &session, const std::string& folder) const {
    std::string stintsFile = folder + "/stints.csv";
    auto reader = csvReader(stintsFile, {"driver_number", "compound", "tyre_age_at_start", "lap_start", "lap_end"});
    for (const auto& row : reader) {
        int driverNumber = row["driver_number"].get<int>();
        std::string compound = row["compound"].get<std::string>();
        int tyreAgeAtStart = row["tyre_age_at_start"].get<int>();
        int lapStart = row["lap_start"].get<int>();
        int lapEnd = row["lap_end"].get<int>();
        session.addStint(driverNumber, Stint(compound, tyreAgeAtStart, lapStart, lapEnd));
    }
}

void Loader::readLaps(Session &session, const std::string& folder) const {
    std::string lapsFile = folder + "/laps.csv";
    auto reader = csvReader(lapsFile, {
        "lap_duration", "driver_number", "lap_number", "date_start", "duration_sector_1", "duration_sector_2", "duration_sector_3", "st_speed", "is_pit_out_lap"
    });
    for (const auto& row : reader) {
        double lapDuration = columnValueOrZero(row, "lap_duration");
        if (lapDuration == 0.0) {
            continue;
        }
        int driverNumber = row["driver_number"].get<int>();
        int lapNumber = row["lap_number"].get<int>();
        std::chrono::sys_time<std::chrono::microseconds> startTime = columnTimestamp(row, "date_start");
        std::array<double, 3> sectors = {
            columnValueOrZero(row, "duration_sector_1"),
            columnValueOrZero(row, "duration_sector_2"),
            columnValueOrZero(row, "duration_sector_3")
        };
        int speedTrap = static_cast<int>(columnValueOrZero(row, "st_speed"));
        bool isPitOutLap = row["is_pit_out_lap"].get<bool>();
        session.addLap(driverNumber, Lap(lapNumber, lapDuration, startTime, sectors, speedTrap, isPitOutLap));
    }
}

Fuel Loader::readFuel(const std::string& folder) const {
    std::string fuelFile = folder + "/fuel.csv";
    auto reader = csvReader(fuelFile, {"start_fuel_kg", "seconds_per_kg"});
    csv::CSVRow row;
    if (!reader.read_row(row)) {
        return Fuel{0, 0};
    }
    double startFuel = row["start_fuel_kg"].get<double>();
    double secondsPerKg = row["seconds_per_kg"].get<double>();
    return Fuel{startFuel, secondsPerKg};
}

void Loader::readPitStops(Session &session, const std::string& folder) const {
    std::string pitStopsFile = folder + "/pit.csv";
    auto reader = csvReader(pitStopsFile, {"driver_number", "lap_number", "lane_duration", "stop_duration", "date"});
    for (const auto& row : reader) {
        int driverNumber = row["driver_number"].get<int>();
        int lapNumber = row["lap_number"].get<int>();
        double pitlaneDuration = row["lane_duration"].get<double>();
        double stopDuration = columnValueOrZero(row, "stop_duration");
        timing::timepoint exitTime = columnTimestamp(row, "date");
        session.addPitStop(driverNumber, PitStop(lapNumber, pitlaneDuration, stopDuration, exitTime));
    }
}

void Loader::readRaceControl(Session &session, const std::string &folder) const {
    std::string raceControlFile = folder + "/race_control.csv";
    auto reader = csvReader(raceControlFile, {"category", "message", "lap_number", "date", "flag"});

    // Safety car state variables + opener & closure lambda
    std::optional<timing::timepoint> safetyCarStart = std::nullopt;
    int safetyCarStartLap;
    std::string safetyCarStartMessage;
    std::optional<std::string> rollingStartMessage = std::nullopt;
    auto closeSafetyCar = [&](timing::timepoint endTime) {
        if (safetyCarStart == std::nullopt) {
            return;
        }
        session.addRaceControlEvent(std::make_unique<SafetyCarPeriod>(*safetyCarStart, safetyCarStartLap, safetyCarStartMessage, endTime));
        safetyCarStart.reset();
    };
    auto openSafetyCar = [&](timing::timepoint announcement, int lap, const std::string& message) {
        closeSafetyCar(announcement); // In case VSC is escalated to full SC
        safetyCarStart = announcement;
        safetyCarStartLap = lap;
        safetyCarStartMessage = message;
    };

    // Red flag state variables + closure lambda
    std::optional<timing::timepoint> redFlagStart = std::nullopt;
    int redFlagStartLap;
    std::string redFlagStartMessage;
    auto closeRedFlag = [&](timing::timepoint endTime) {
        if (redFlagStart == std::nullopt) {
            return;
        }
        session.addRaceControlEvent(std::make_unique<RedFlag>(*redFlagStart, redFlagStartLap, redFlagStartMessage, endTime));
        redFlagStart.reset();
    };

    for (const auto& row : reader) {
        std::string category = row["category"].get<std::string>();
        std::string message = row["message"].get<std::string>();
        int lapNumber = row["lap_number"].get<int>();
        timing::timepoint announcementTime = columnTimestamp(row, "date");
        std::string flag = row["flag"].get<std::string>();

        if (category == "Other") {
            if (message.contains("DELETED")) {
                int driver = findCarNumber(message), lap = findDeletedLapNumber(message);
                if (driver == 0 || lap == 0) {
                    continue;
                }
                session.addRaceControlEvent(std::make_unique<TrackLimitsDeletion>(announcementTime, lapNumber, message, driver, lap));
            }
            else if (message.contains("RACE WILL RESUME") && message.contains("ROLLING START")) {
                rollingStartMessage = message;
            }
            else if (message.contains("SAFETY CAR WILL ENTER PITS")) {
                closeSafetyCar(announcementTime);
            }
        }

        if (category == "SafetyCar") {
            if (message.contains("DEPLOYED")) {
                openSafetyCar(announcementTime, lapNumber, message);
            }
            else if (message.contains("IN THIS LAP") || message.contains("ENDING")) {
                closeSafetyCar(announcementTime);
            }
        }

        if (category == "Flag") {
            if (flag == "RED") {
                closeSafetyCar(announcementTime); // Red flag ends a SC/VSC period

                redFlagStart = announcementTime;
                redFlagStartLap = lapNumber;
                redFlagStartMessage = message;
            }
            else if (flag == "BLUE") {
                int driver = findCarNumber(message);
                if (driver == 0) {
                    continue;
                }
                session.addRaceControlEvent(std::make_unique<BlueFlag>(announcementTime, lapNumber, message, driver));
            }
        }

        if (category == "SessionStatus") {
            if (message == "SESSION FINISHED") {
                closeSafetyCar(announcementTime); // Session ending under SC/VSC
                closeRedFlag(announcementTime); // Session ending under red flag
            }

            // Session resumes from red flag interruption
            else if (message == "SESSION STARTED") {
                closeRedFlag(announcementTime);
                // Race resuming from red flag with rolling start (laps behind safety car)
                if (rollingStartMessage != std::nullopt) {
                    openSafetyCar(announcementTime, lapNumber, *rollingStartMessage);
                }
            }
        }
    }
}

Session Loader::load(const std::string &event, const std::string& sessionType) const {
    const std::string folder = sessionFolder(event, sessionType);
    Session session(event + " " + sessionType);
    readDrivers(session, folder);
    readStints(session, folder);
    readLaps(session, folder);
    readPitStops(session, folder);
    readRaceControl(session, folder);
    session.applyFuelCorrection(readFuel(folder));
    session.applyRaceControlEvents();
    return session;
}

std::vector<std::string> Loader::availableEvents(const std::string &sessionType) const {
    std::vector<std::string> events;
    for (const auto& entry : std::filesystem::directory_iterator(rootFolder)) {
        if (!entry.is_directory()) {
            continue;
        }
        const auto sessionPath = entry.path() / sessionType;
        if (!std::filesystem::exists(sessionPath)) {
            continue;
        }
        events.push_back(entry.path().filename().string());
    }
    std::ranges::sort(events);
    return events;
}

std::ostream& operator<<(std::ostream &os, const Loader &loader) {
    os << "Data root: " << loader.rootFolder << '\n';
    return os;
}
