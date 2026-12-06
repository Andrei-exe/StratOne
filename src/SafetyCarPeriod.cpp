//
// Created by Andrei on 24-Nov-26.
//

#include "SafetyCarPeriod.h"
#include "Lap.h"
#include "PitStop.h"

SafetyCarPeriod::SafetyCarPeriod(std::chrono::sys_time<std::chrono::microseconds> announcementTime_, int announcementLap_, const std::string &message_, std::chrono::sys_time<std::chrono::microseconds> endTime_) :
    RaceControlEvent(announcementTime_, announcementLap_, message_), endTime(endTime_) {}

void SafetyCarPeriod::printDetails(std::ostream &os) const {
    os << " (duration " << secondsSinceAnnouncement(endTime) << "s)";
}

bool SafetyCarPeriod::affectsLap(int, const Lap& lap) const {
    return lap.overlaps(getAnnouncementTime(), endTime);
}

double SafetyCarPeriod::adjustedPitLoss(const PitStop& pitStop, double normalPitLoss) const {
    if (pitStop.overlaps(getAnnouncementTime(), endTime)) {
        return normalPitLoss * pitLossFactor;
    }
    return normalPitLoss;
}
