//
// Created by Andrei on 24-Nov-26.
//

#include "TrackLimitsDeletion.h"
#include "Lap.h"

TrackLimitsDeletion::TrackLimitsDeletion(std::chrono::sys_time<std::chrono::microseconds> announcementTime_, int announcementLap_, const std::string &message_, int driverNumber_, int deletedLapNumber_) :
    RaceControlEvent(announcementTime_, announcementLap_, message_), driverNumber(driverNumber_), deletedLapNumber(deletedLapNumber_){}

bool TrackLimitsDeletion::affectsLap(int driver, const Lap& lap) const {
    return driver == driverNumber && lap.getLapNumber() == deletedLapNumber;
}

std::unique_ptr<RaceControlEvent> TrackLimitsDeletion::clone() const {
    return std::make_unique<TrackLimitsDeletion>(*this);
}
