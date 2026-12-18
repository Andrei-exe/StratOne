//
// Created by Andrei on 24-Nov-26.
//

#include "RedFlag.h"
#include "Lap.h"
#include "PitStop.h"
#include "Timing.h"

RedFlag::RedFlag(std::chrono::sys_time<std::chrono::microseconds> announcementTime_, int announcementLap_, const std::string &message_, std::chrono::sys_time<std::chrono::microseconds> restartTime_) :
    RaceControlEvent(announcementTime_, announcementLap_, message_), restartTime(restartTime_) {}

void RedFlag::printDetails(std::ostream &os) const {
    os << " (Stopped for " << timing::formatDuration(secondsSinceAnnouncement(restartTime)) << ")";
}

bool RedFlag::isLapAffected(int, const Lap& lap) const {
    return lap.overlaps(getAnnouncementTime(), restartTime);
}

bool RedFlag::coversPitStop(const PitStop& pitStop) const {
    return pitStop.overlaps(getAnnouncementTime(), restartTime);
}

double RedFlag::pitLossUnderEvent(double) const {
    return 0.0;
}

std::unique_ptr<RaceControlEvent> RedFlag::clone() const {
    return std::make_unique<RedFlag>(*this);
}
