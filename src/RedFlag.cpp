//
// Created by Andrei on 24-Nov-26.
//

#include "RedFlag.h"
#include "Lap.h"
#include "PitStop.h"

RedFlag::RedFlag(std::chrono::sys_time<std::chrono::microseconds> announcementTime_, int announcementLap_, const std::string &message_, std::chrono::sys_time<std::chrono::microseconds> restartTime_) :
    RaceControlEvent(announcementTime_, announcementLap_, message_), restartTime(restartTime_) {}

void RedFlag::printDetails(std::ostream &os) const {
    os << " (Stopped for " << secondsSinceAnnouncement(restartTime) << "s)";
}

bool RedFlag::affectsLap(int, const Lap& lap) const {
    return lap.overlaps(getAnnouncementTime(), restartTime);
}

double RedFlag::adjustedPitLoss(const PitStop& pitStop, double normalPitLoss) const {
    if (pitStop.overlaps(getAnnouncementTime(), restartTime)) {
        return 0;
    }
    return normalPitLoss;
}

std::unique_ptr<RaceControlEvent> RedFlag::clone() const {
    return std::make_unique<RedFlag>(*this);
}
