//
// Created by Andrei on 24-Nov-26.
//

#ifndef OOP_TRACKLIMITSDELETION_H
#define OOP_TRACKLIMITSDELETION_H
#include "RaceControlEvent.h"

class Driver;

class TrackLimitsDeletion : public RaceControlEvent {
    int driverNumber;
    int deletedLapNumber;
    static constexpr int blackAndWhiteFlagStrike = 3;
    static constexpr int penaltyStrike = 4;

    bool isLapAffected(int driver, const Lap& lap) const override;

public:
    TrackLimitsDeletion(std::chrono::sys_time<std::chrono::microseconds> announcementTime_, int announcementLap_, const std::string& message_, int driverNumber_, int deletedLapNumber_);
    bool isForDriver(const Driver& driver) const;
    static std::string strikeConsequence(int strikeNumber);
    std::unique_ptr<RaceControlEvent> clone() const override;
};


#endif //OOP_TRACKLIMITSDELETION_H
