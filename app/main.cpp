#include "Session.h"
#include "Loader.h"
#include "Exceptions.h"
#include <iostream>
#include <tabulate.hpp>

namespace {
    // Begin helpers
    constexpr double minDifPitstop = 0.01;

    std::string tableDifferenceCell(double dif) {
        if (std::abs(dif) > minDifPitstop) {
            return timing::formatSeconds(dif);
        }
        return "-";
    }

    void formatTableHeaderAndRows(tabulate::Table& table) {
        if (table.size() < 2) {
            return;
        }
        table[0].format().font_style({tabulate::FontStyle::bold});
        for (std::size_t i = 2; i < table.size(); ++i) {
            table[i].format().hide_border_top();
        }
    }

    void addVectorAsRow(tabulate::Table& table, const std::vector<std::string>& data) {
        table.add_row(tabulate::Table::Row_t(data.begin(), data.end()));
    }

    void alignColumnsRight(tabulate::Table& table, std::size_t firstColumn) {
        for (std::size_t i = 1; i < table.size(); ++i) {
            for (std::size_t j = firstColumn; j < table[i].size(); ++j) {
                table[i][j].format().font_align(tabulate::FontAlign::right);
            }
        }
    }
    // End helpers

    std::string chooseEvent(const Loader& loader, const std::string& sessionType) {
        const std::vector<std::string> events = loader.availableEvents(sessionType);
        if (events.empty()) {
            std::cout << "\nNo events found\n";
            return "";
        }
        while (true) {
            for (size_t i = 0; i < events.size(); ++i) {
                std::cout << i + 1 << ". " << events[i] << '\n';
            }
            std::cout << "\nChoose event: ";
            int option;
            if (!(std::cin >> option)) {
                std::cout << "\nError reading option\n";
                return "";
            }
            if (option <= 0 || option > static_cast<int>(events.size())) {
                std::cout << "\nInvalid option\n\n";
                continue;
            }
            return events[static_cast<std::size_t>(option - 1)];
        }
    }

    const Driver* readDriver(const Session& session) {
        std::cout << '\n' << session;
        std::string acronym;
        std::cout << "\nDriver acronym: ";
        if (!(std::cin >> acronym)) {
            std::cout << "\nError reading acronym\n";
            return nullptr;
        }
        const Driver* driver = session.findDriverByAcronym(acronym);
        if (driver == nullptr) {
            std::cout << "\nError finding driver\n";
            return nullptr;
        }
        return driver;
    }

    void showDriverInfo(const Session& session) {
        const Driver* driver = readDriver(session);
        if (driver == nullptr) {
            return;
        }
        std::cout << '\n' << *driver << '\n';

        const Lap* fastestLap = driver->fastestLap();
        if (fastestLap == nullptr) {
            std::cout << "\nNo lap data\n";
        } else {
            std::cout << driver->getAcronym() << " fastest lap: " << *fastestLap << '\n';
        }
        const double idealLap = driver->idealLapTime();
        std::cout << driver->getAcronym() << " ideal lap time: ";
        if (idealLap > 0) {
            std::cout << timing::formatDuration(idealLap) << '\n';
        } else {
            std::cout << "-\n";
        }
        std::cout << driver->getAcronym() << " top speed: " << driver->topSpeed() << "km/h\n";
    }

    void showFastestLap(const Session& session) {
        const Driver* driver = session.fastestLapDriver();
        if (driver == nullptr) {
            std::cout << "\nError finding driver\n";
            return;
        }

        const Lap* fastestLap = driver->fastestLap();
        if (fastestLap == nullptr) {
            std::cout << "\nNo lap data\n";
            return;
        }
        std::cout << "\nFastest lap: " << driver->getAcronym() << " - " << *fastestLap << '\n';
    }

    void showIdealLap(const Session& session) {
        const Driver* driver = session.idealFastestDriver();
        if (driver == nullptr) {
            std::cout << "\nError finding driver\n";
            return;
        }
        std::cout << "\nIdeal lap: " << timing::formatDuration(driver->idealLapTime()) << " by " << driver->getAcronym() << '\n';
    }

    void showStrategyReport(const Session& session) {
        const Driver* driver = readDriver(session);
        if (driver == nullptr) {
            return;
        }
        if (!session.isDryRace()) {
            std::cout << "\nStrategy report not available for wet races yet\n";
            return;
        }
        Strategy strategy = session.strategy();
        double deg = driver->averageDeg();
        int optimalStops = strategy.optimalStops(deg);
        if (optimalStops == 0) {
            std::cout << "\nNot enough data for strategy estimate\n";
            return;
        }
        int actualStops = driver->pitStopCount();
        std::cout << '\n' << strategy
            << "\nAverage degradation: " << deg
            << "\nOptimal stops: " << optimalStops
            << "\nOptimal stint length: " << strategy.optimalStintLength(deg)
            << "\nActual stops: " << actualStops << '\n';
        int diff = actualStops - optimalStops;
        if (diff == 0) {
            std::cout << "\nStrategy matched the optimum\n";
        }
        else if (diff > 0) {
            std::cout << '\n' << diff << " more stop(s) than optimal\n";
        }
        else {
            std::cout << '\n' << optimalStops - actualStops << " fewer stop(s) than optimal\n";
        }
    }

    void showStandings(const Session& session) {
        std::cout << "\nLap number: ";
        int lapNr;
        if (!(std::cin >> lapNr)) {
            std::cout << "\nError reading lap number\n";
            return;
        }
        try {
            const auto standings = session.standingsAfterLap(lapNr);
            if (standings.empty()) {
                std::cout << "\nNo data for lap " << lapNr << "\n";
                return;
            }
            tabulate::Table table;
            addVectorAsRow(table, Standing::tableHeader());
            for (const auto& standing : standings) {
                addVectorAsRow(table, standing.tableRow());
            }
            formatTableHeaderAndRows(table);
            alignColumnsRight(table, 2);
            std::cout << table << '\n';
        } catch (const InvalidRequestError& e) {
            std::cout << e.what() << "\n";
        }
    }

    void showMovers(const Session& session) {
        const auto changes = session.positionChanges();
        if (changes.empty()) {
            std::cout << "\nNo data for changes\n";
            return;
        }
        tabulate::Table table;
        addVectorAsRow(table, PositionChange::tableHeader());
        for (const auto& change : changes) {
            addVectorAsRow(table, change.tableRow());
            auto& last = table[table.size() - 1];
            if (change.positionsGained() > 0) {
                last[3].format().font_color(tabulate::Color::green);
            } else if (change.positionsGained() < 0) {
                last[3].format().font_color(tabulate::Color::red);
            }
        }
        formatTableHeaderAndRows(table);
        alignColumnsRight(table, 1);
        std::cout << table << '\n';
    }

    void showFastestPitstop(const Session& session) {
        const Driver* driver = session.fastestPitstopDriver();
        if (driver == nullptr) {
            std::cout << "\nNo pitstop data\n";
            return;
        }
        std::cout << "\nFastest pitstop: " << driver->getAcronym() << " - " << *(driver->fastestPitStop()) << '\n';
    }

    void showPitDuels(const Session& session) {
        if (!session.isDryRace()) {
            std::cout << "\nPit duels analysis not available for wet races\n";
            return;
        }
        const auto duels = session.pitDuels();
        if (duels.empty()) {
            std::cout << "\nNo data for pit duels\n";
            return;
        }
        tabulate::Table table;
        addVectorAsRow(table, PitDuel::tableHeader());
        for (const auto& duel : duels) {
            addVectorAsRow(table, duel.tableRow());
            auto& last = table[table.size() - 1];
            if (duel.worked()) {
                last[4].format().font_color(tabulate::Color::green);
            } else {
                last[4].format().font_color(tabulate::Color::red);
            }
        }
        formatTableHeaderAndRows(table);
        alignColumnsRight(table, 6);
        std::cout << table << '\n';
    }

    void showPitStopCosts(const Session& session) {
        const Driver* driver = readDriver(session);
        if (driver == nullptr) {
            return;
        }
        const auto costs = session.realPitStopCosts(*driver);
        if (costs.empty()) {
            std::cout << "\nNo pit stops\n";
            return;
        }
        const double normalLoss = session.pitLoss();
        std::cout << "\nNormal pit loss for this race: " << timing::formatSeconds(normalLoss) << "\n\n";

        tabulate::Table table;
        table.add_row({"Lap", "Real cost", "vs normal"});
        double totalLoss = 0.0;
        for (const auto& cost : costs) {
            double diff = cost.second - normalLoss;
            table.add_row({std::to_string(cost.first), timing::formatSeconds(cost.second), tableDifferenceCell(diff)});
            totalLoss += cost.second;
        }
        table.add_row({"Total", timing::formatSeconds(totalLoss), tableDifferenceCell(totalLoss - normalLoss * static_cast<double>(costs.size()))});

        formatTableHeaderAndRows(table);
        alignColumnsRight(table, 1);
        table[table.size() - 1].format()
            .font_style({tabulate::FontStyle::bold})
            .show_border_top();
        std::cout << table << '\n';
    }

    void showTrackLimits(const Session& session) {
        const Driver* driver = readDriver(session);
        if (driver == nullptr) {
            return;
        }
        const auto trackLimits = session.trackLimitsDeletions(*driver);
        if (trackLimits.empty()) {
            std::cout << "\nNo track limits deletions\n";
            return;
        }
        for (std::size_t i = 0; i < trackLimits.size(); ++i) {
            std::cout << "Strike " << i + 1 << ": " << *trackLimits[i];
            const auto consequence = TrackLimitsDeletion::strikeConsequence(static_cast<int>(i) + 1);
            if (!consequence.empty()) {
                std::cout << " => " << consequence;
            }
            std::cout << '\n';
        }
    }

    enum class MenuResult { Exit, ChangeSession };

    MenuResult runMenu(const Session& session) {
        while (true) {
            std::cout << "\n1. Driver info\n" << "2. Fastest lap\n" << "3. Ideal lap\n" << "4. Strategy report\n" << "5. Standings on any lap\n"
                      << "6. Position changes\n" << "7. Fastest pitstop\n" << "8. Pit duels\n" << "9. Race control events\n" << "10. Pitstop time loss/gain\n"
                      << "11. Track limits report\n" << "\n12. Change session\n" << "0. Exit\n\n" << "Option: ";
            int option;
            if (!(std::cin >> option)) {
                std::cout << "\nError reading option\n";
                return MenuResult::Exit;
            }
            switch (option) {
                case 1:
                    showDriverInfo(session);
                    break;
                case 2:
                    showFastestLap(session);
                    break;
                case 3:
                    showIdealLap(session);
                    break;
                case 4:
                    showStrategyReport(session);
                    break;
                case 5:
                    showStandings(session);
                    break;
                case 6:
                    showMovers(session);
                    break;
                case 7:
                    showFastestPitstop(session);
                    break;
                case 8:
                    showPitDuels(session);
                    break;
                case 9:
                    session.printRaceControl(std::cout);
                    break;
                case 10:
                    showPitStopCosts(session);
                    break;
                case 11:
                    showTrackLimits(session);
                    break;
                case 12:
                    return MenuResult::ChangeSession;
                case 0:
                    return MenuResult::Exit;
                default:
                    std::cout << "\nInvalid option\n";
            }
        }
    }
}

int main() {
    Loader loader("assets");
    const std::string sessionType = "race";
    while (true) {
        const std::string event = chooseEvent(loader, sessionType);
        if (event.empty()) {
            return 0;
        }
        try {
            Session session(loader.load(event, sessionType));
            if (runMenu(session) == MenuResult::Exit) {
                return 0;
            }
        } catch (const MissingDataError& e) {
            std::cout << "Session " << event << " is incomplete: " << e.what() << '\n';
        } catch (const StratOneError& e) {
            std::cout << "Could not load session: " << e.what() << '\n';
        }
    }
}
