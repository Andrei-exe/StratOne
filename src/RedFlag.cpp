//
// Created by Andrei on 24-Nov-26.
//

#include "RedFlag.h"
#include "Lap.h"

RedFlag::RedFlag(std::chrono::sys_time<std::chrono::microseconds> announcementTime_, int announcementLap_, const std::string &message_, std::chrono::sys_time<std::chrono::microseconds> restartTime_) :
    RaceControlEvent(announcementTime_, announcementLap_, message_), restartTime(restartTime_) {}

void RedFlag::printDetails(std::ostream &os) const {
    os << " (Stopped for " << secondsSinceAnnouncement(restartTime) << "s)";
}

// Similar to SafetyCarPeriod counterpart, but this will be used to mitigate wrong pitLoss calculations (during red flags pit times >= 10 min)
// and strategy calculation (tyres can be changed for free under red flags)
bool RedFlag::affectsLap(int, const Lap& lap) const {
    return lap.overlaps(getAnnouncementTime(), restartTime);
}

// double RedFlag::adjustedPitLoss(int lap, double typicalStopTime) const {
//     if (lap == getAnnouncementLap()) {
//         return 0;
//     }
//     return typicalStopTime;
// }
