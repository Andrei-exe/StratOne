//
// Created by Andrei on 28-Oct-26.
//

#ifndef OOP_SESSION_H
#define OOP_SESSION_H
#include <string>
#include <chrono>
#include <iostream>
#include <utility>
#include <optional>
#include <memory>
#include "Driver.h"
#include "PositionChange.h"
#include "Standing.h"
#include "Strategy.h"
#include "PitDuel.h"
#include "RaceControlEvent.h"
#include "TrackLimitsDeletion.h"


class Session {
    std::string name;
    std::vector<Driver> drivers;
    std::vector<std::unique_ptr<RaceControlEvent>> raceControlEvents;

    Driver* findDriverByNumber(int number);
    int sessionLength() const;
    std::vector<std::pair<const Driver*, std::chrono::sys_time<std::chrono::microseconds>>> crossingOrder(int lapNumber) const;
    std::vector<const Driver*> finalOrder() const;
    static int positionInCrossings(const std::vector<std::pair<const Driver*, std::chrono::sys_time<std::chrono::microseconds>>>& crossings, const Driver* driver);
    static std::optional<PitDuel> pitDuelBetween(const Driver& firstPitter, int inLap, const Driver& rivalPitter);
    bool isLapAffectedByRaceControlEvent(int driverNumber, const Lap& lap) const;
    double realPitLoss(const PitStop& pitStop, double normalPitLoss) const;

public:
    explicit Session(const std::string& name_);
    Session(const Session& other);
    Session& operator=(Session other);
    friend void swap(Session& firstSession, Session& secondSession) noexcept;

    void addDriver(int number, const Driver& driver);
    void addRaceControlEvent(std::unique_ptr<RaceControlEvent> event);
    const Driver* findDriverByAcronym(const std::string& acronym) const;

    const Driver* idealFastestDriver() const;
    const Driver* fastestLapDriver() const;
    const Driver* fastestPitstopDriver() const;

    bool addStint(int number, const Stint& stint);
    bool addLap(int number, const Lap& lap);
    void applyFuelCorrection(const Fuel& fuel);
    bool addPitStop(int number, const PitStop& pitStop);
    double pitLoss() const;
    Strategy strategy() const;
    bool isDryRace() const;
    std::vector<Standing> standingsAfterLap(int lapNumber) const;
    std::vector<PositionChange> positionChanges() const;
    std::vector<PitDuel> pitDuels() const;
    void applyRaceControlEvents();
    std::vector<std::pair<int, double>> realPitStopCosts(const Driver& driver) const;
    std::vector<const TrackLimitsDeletion*> trackLimitsDeletions(const Driver& driver) const;

    void printRaceControl(std::ostream& os) const;
    friend std::ostream& operator<<(std::ostream& os, const Session& session);
};


#endif //OOP_SESSION_H
