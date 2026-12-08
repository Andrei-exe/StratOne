//
// Created by Andrei on 28-Oct-26.
//

#include "Session.h"
#include "Statistics.h"
#include "Exceptions.h"
#include <algorithm>
#include <cmath>
#include <utility>

Session::Session(const std::string& name_) : name(name_) {}

Session::Session(const Session &other) : name(other.name), drivers(other.drivers) {
    for (const auto& event : other.raceControlEvents) {
        raceControlEvents.push_back(event->clone());
    }
}

Session& Session::operator=(Session other) {
    swap(*this, other);
    return *this;
}

void swap(Session &firstSession, Session &secondSession) noexcept {
    using std::swap;
    swap(firstSession.name, secondSession.name);
    swap(firstSession.drivers, secondSession.drivers);
    swap(firstSession.raceControlEvents, secondSession.raceControlEvents);
}

void Session::addDriver(int number, const Driver& driver) {
    Driver* existingDriver = findDriverByNumber(number);
    if (existingDriver != nullptr) {
        *existingDriver = driver;
        return;
    }
    drivers.push_back(driver);
}

void Session::addRaceControlEvent(std::unique_ptr<RaceControlEvent> event) {
    if (event != nullptr) {
        raceControlEvents.push_back(std::move(event));
    }
}

const Driver *Session::idealFastestDriver() const {
    const Driver* fastest = nullptr;
    for (const Driver& driver : drivers) {
        double idealTime = driver.idealLapTime();
        if (idealTime > 0 && (fastest == nullptr || idealTime < fastest->idealLapTime())) {
            fastest = &driver;
        }
    }
    return fastest;
}

const Driver *Session::fastestLapDriver() const {
    const Driver* fastest = nullptr;
    const Lap* lap = nullptr;
    for (const Driver& driver : drivers) {
        const Lap* temp = driver.fastestLap();
        if (temp != nullptr && (fastest == nullptr || temp->isFasterThan(*lap))) {
            fastest = &driver;
            lap = temp;
        }
    }
    return fastest;
}

const Driver *Session::fastestPitstopDriver() const {
    const Driver* fastest = nullptr;
    for (const Driver& driver : drivers) {
        const PitStop* temp = driver.fastestPitStop();
        if (temp == nullptr) {
            continue;
        }
        if (fastest == nullptr || temp->isFasterThan(*(fastest->fastestPitStop()))) {
            fastest = &driver;
        }
    }
    return fastest;
}

Driver *Session::findDriverByNumber(int number) {
    for (Driver& driver : drivers) {
        if (driver.hasNumber(number)) {
            return &driver;
        }
    }
    return nullptr;
}

int Session::sessionLength() const {
    int length = 0;
    for (const Driver& driver : drivers) {
        if (driver.lastLapNumber() > length) {
            length = driver.lastLapNumber();
        }
    }
    return length;
}

std::vector<std::pair<const Driver *, std::chrono::sys_time<std::chrono::microseconds>>> Session::crossingOrder(int lapNumber) const {
    std::vector<std::pair<const Driver*, std::chrono::sys_time<std::chrono::microseconds>>> crossings;
    for (const Driver& driver : drivers) {
        const Lap* lap = driver.findLap(lapNumber);
        if (lap == nullptr || !lap->hasStartTime()) {
            continue;
        }
        crossings.emplace_back(&driver, lap->endTime());
    }
    std::ranges::sort(crossings, [](const auto& a, const auto& b) {
        return a.second < b.second;
    });
    return crossings;
}

std::vector<const Driver*> Session::finalOrder() const {
    std::vector<const Driver*> finalClassification;
    for (const Driver& driver : drivers) {
        const Lap* finalDriverLap = driver.findLap(driver.lastLapNumber());
        if (finalDriverLap == nullptr || !finalDriverLap->hasStartTime()) {
            continue;
        }
        finalClassification.push_back(&driver);
    }
    std::ranges::sort(finalClassification, [](const auto& a, const auto& b) {
        if (a->lastLapNumber() != b->lastLapNumber()) {
            return a->lastLapNumber() > b->lastLapNumber();
        }
        return (a->findLap(a->lastLapNumber()))->endTime() < (b->findLap(b->lastLapNumber()))->endTime();
    });
    return finalClassification;
}

int Session::positionInCrossings(const std::vector<std::pair<const Driver*, std::chrono::sys_time<std::chrono::microseconds>>> &crossings, const Driver *driver) {
    for (std::size_t j = 0; j < crossings.size(); ++j) {
        if (crossings[j].first == driver) {
            return static_cast<int>(j) + 1;
        }
    }
    return 0;
}

std::optional<PitDuel> Session::pitDuelBetween(const Driver &firstPitter, int inLap, const Driver &rivalPitter) {
    constexpr double maxGapToConsiderDuel = 5.0;
    constexpr int maxLapsUntilRivalStops = 3;
    if (rivalPitter.firstPitBetweenLaps(inLap, inLap)) {
        return std::nullopt;
    }

    const std::optional<int> rivalPitLap = rivalPitter.firstPitBetweenLaps(inLap + 1, inLap + maxLapsUntilRivalStops);
    if (!rivalPitLap) {
        return std::nullopt;
    }

    const std::optional<double> gapBefore = firstPitter.gapTo(rivalPitter, inLap - 1);
    if (!gapBefore || std::abs(*gapBefore) > maxGapToConsiderDuel) {
        return std::nullopt;
    }

    const std::optional<double> gapAfter = firstPitter.gapTo(rivalPitter, *rivalPitLap + 1);
    if (!gapAfter) {
        return std::nullopt;
    }

    return PitDuel(firstPitter.getAcronym(), rivalPitter.getAcronym(), inLap, *rivalPitLap, *gapBefore, *gapAfter);
}

bool Session::isLapAffectedByRaceControlEvent(int driverNumber, const Lap &lap) const {
    for (const auto& event : raceControlEvents) {
        if (event->affectsLap(driverNumber, lap)) {
            return true;
        }
    }
    return false;
}

double Session::realPitLoss(const PitStop &pitStop, double normalPitLoss) const {
    double loss = normalPitLoss;
    for (const auto& event : raceControlEvents) {
        loss = event->adjustedPitLoss(pitStop, loss);
    }
    return loss;
}

const Driver *Session::findDriverByAcronym(const std::string& acronym) const {
    for (const Driver& driver : drivers) {
        if (driver.hasAcronym(acronym)) {
            return &driver;
        }
    }
    return nullptr;
}

bool Session::addStint(int number, const Stint &stint) {
    Driver* driver = findDriverByNumber(number);
    if (driver != nullptr) {
        driver->addStint(stint);
        return true;
    }
    return false;
}

bool Session::addLap(int number, const Lap &lap) {
    Driver* driver = findDriverByNumber(number);
    if (driver != nullptr) {
        return driver->addLap(lap);
    }
    return false;
}

void Session::applyFuelCorrection(const Fuel &fuel) {
    int length = sessionLength();
    for (Driver& driver : drivers) {
        driver.applyFuelCorrection(fuel, length);
    }
}

bool Session::addPitStop(int number, const PitStop &pitStop) {
    Driver* driver = findDriverByNumber(number);
    if (driver == nullptr) {
        return false;
    }
    driver->addPitStop(pitStop);
    return true;
}

double Session::pitLoss() const {
    std::vector<double> pitLoss;
    for (const Driver& driver : drivers) {
        std::vector<double> durations = driver.pitLaneDurations();
        pitLoss.insert(pitLoss.end(), durations.begin(), durations.end());
    }
    return stats::median(pitLoss);
}

Strategy Session::strategy() const {
    return Strategy{pitLoss(), sessionLength()};
}

bool Session::isDryRace() const {
    for (const Driver& driver : drivers) {
        if (!driver.racedOnSlicksOnly()) {
            return false;
        }
    }
    return true;
}

std::vector<Standing> Session::standingsAfterLap(int lapNumber) const {
    const int sessionLen = sessionLength();
    if (lapNumber < 1 || lapNumber > sessionLen) {
        throw InvalidRequestError("lap " + std::to_string(lapNumber) + " doesn't exist, must be between 1 and " + std::to_string(sessionLen));
    }
    const auto crossings = crossingOrder(lapNumber);
    if (crossings.empty()) {
        return {};
    }
    const auto leaderTime = crossings[0].second;
    std::vector<Standing> standings;
    for (std::size_t i = 0; i < crossings.size(); ++i) {
        const double gap = std::chrono::duration<double>(crossings[i].second - leaderTime).count();
        standings.emplace_back(crossings[i].first->getAcronym(), static_cast<int>(i) + 1, gap);
    }
    return standings;
}

std::vector<PositionChange> Session::positionChanges() const {
    const auto start = crossingOrder(1);
    const auto finish = finalOrder();
    std::vector<PositionChange> changes;
    for (std::size_t i = 0; i < finish.size(); ++i) {
        int startPos = positionInCrossings(start, finish[i]);
        if (startPos == 0) {
            continue;
        }
        changes.emplace_back(finish[i]->getAcronym(), startPos, static_cast<int>(i) + 1);
    }
    std::ranges::stable_sort(changes, [](const PositionChange& a, const PositionChange& b) {
        return a.positionsGained() > b.positionsGained();
    });
    return changes;
}

std::vector<PitDuel> Session::pitDuels() const {
    std::vector<PitDuel> duels;
    for (const Driver& driver : drivers) {
        for (const int pitLap : driver.pitLaps()) {
            const auto order = crossingOrder(pitLap - 1);
            const int pos = positionInCrossings(order, &driver);
            if (pos == 0) {
                continue;
            }
            std::vector<std::size_t> rivalIndexes;
            if (pos >= 2) {
                rivalIndexes.push_back(static_cast<std::size_t>(pos - 2));
            }
            if (static_cast<std::size_t>(pos) < order.size()) {
                rivalIndexes.push_back(static_cast<std::size_t>(pos));
            }
            for (const std::size_t index : rivalIndexes) {
                if (const auto duel = pitDuelBetween(driver, pitLap, *order[index].first)) {
                    duels.emplace_back(*duel);
                }
            }
        }
    }
    std::ranges::stable_sort(duels, [](const PitDuel& a, const PitDuel& b) {
        return a.isEarlierThan(b);
    });

    return duels;
}

void Session::applyRaceControlEvents() {
    const auto isLapAffected = [&](int driverNumber, const Lap& lap) {
        return isLapAffectedByRaceControlEvent(driverNumber, lap);
    };
    for (Driver& driver : drivers) {
        driver.markAffectedLaps(isLapAffected);
    }
}

void Session::printRaceControl(std::ostream &os) const {
    if (raceControlEvents.empty()) {
        os << "No race control events";
        return;
    }
    for (const auto& event : raceControlEvents) {
        os << *event << '\n';
    }
}

std::vector<std::pair<int, double>> Session::realPitStopCosts(const Driver &driver) const {
    const double normalLoss = pitLoss();
    const auto realLoss = [&](const PitStop& pitStop) {
        return realPitLoss(pitStop, normalLoss);
    };
    return driver.pitStopCosts(realLoss);
}

std::vector<const TrackLimitsDeletion *> Session::trackLimitsDeletions(const Driver &driver) const {
    std::vector<const TrackLimitsDeletion*> deletions;
    for (const auto& event : raceControlEvents) {
        const auto* deletion = dynamic_cast<const TrackLimitsDeletion*>(event.get());
        if (deletion == nullptr) {
            continue;
        }
        if (!deletion->isForDriver(driver)) {
            continue;
        }
        deletions.push_back(deletion);
    }
    return deletions;
}

std::ostream& operator<<(std::ostream& os, const Session& session) {
    os << "=== " << session.name << " ===\n";
    for (const Driver& driver : session.drivers) {
        os << driver.summary() << '\n';
    }
    return os;
}
