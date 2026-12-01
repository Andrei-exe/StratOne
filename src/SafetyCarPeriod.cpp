//
// Created by Andrei on 24-Nov-26.
//

#include "SafetyCarPeriod.h"
#include "Lap.h"

SafetyCarPeriod::SafetyCarPeriod(std::chrono::sys_time<std::chrono::microseconds> announcementTime_, int announcementLap_, const std::string &message_, std::chrono::sys_time<std::chrono::microseconds> endTime_) :
    RaceControlEvent(announcementTime_, announcementLap_, message_), endTime(endTime_) {}

void SafetyCarPeriod::printDetails(std::ostream &os) const {
    os << " (duration " << secondsSinceAnnouncement(endTime) << "s)";
}

bool SafetyCarPeriod::affectsLap(int, const Lap& lap) const {
    return lap.overlaps(getAnnouncementTime(), endTime);
}

// double SafetyCarPeriod::adjustedPitLoss(int lap, double typicalStopTime) const {
//     if (lap >= getAnnouncementLap() && lap <= endLap) {
//         return typicalStopTime * pitLossFactor;
//     }
//     return typicalStopTime;
// }
