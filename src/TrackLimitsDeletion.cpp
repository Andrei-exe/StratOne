//
// Created by Andrei on 24-Nov-26.
//

#include "TrackLimitsDeletion.h"
#include "Lap.h"
#include "Driver.h"

TrackLimitsDeletion::TrackLimitsDeletion(std::chrono::sys_time<std::chrono::microseconds> announcementTime_, int announcementLap_, const std::string &message_, int driverNumber_, int deletedLapNumber_) :
    RaceControlEvent(announcementTime_, announcementLap_, message_), driverNumber(driverNumber_), deletedLapNumber(deletedLapNumber_){}

bool TrackLimitsDeletion::isLapAffected(int driver, const Lap& lap) const {
    return driver == driverNumber && lap.getLapNumber() == deletedLapNumber;
}

bool TrackLimitsDeletion::isForDriver(const Driver &driver) const {
    return driver.hasNumber(driverNumber);
}

std::string TrackLimitsDeletion::strikeConsequence(int strikeNumber) {
    if (strikeNumber == blackAndWhiteFlagStrike) {
        return "Black and white flag";
    }
    if (strikeNumber >= penaltyStrike) {
        return "5s time penalty";
    }
    return "";
}

std::unique_ptr<RaceControlEvent> TrackLimitsDeletion::clone() const {
    return std::make_unique<TrackLimitsDeletion>(*this);
}
