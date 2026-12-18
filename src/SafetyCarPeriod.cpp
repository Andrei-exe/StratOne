//
// Created by Andrei on 24-Nov-26.
//

#include "SafetyCarPeriod.h"
#include "Lap.h"
#include "PitStop.h"

SafetyCarPeriod::SafetyCarPeriod(timing::timepoint announcementTime_, int announcementLap_, const std::string &message_, timing::timepoint endTime_) :
    RaceControlEvent(announcementTime_, announcementLap_, message_), endTime(endTime_) {}

void SafetyCarPeriod::printDetails(std::ostream &os) const {
    os << " (duration " << timing::formatDuration(secondsSinceAnnouncement(endTime)) << ")";
}

bool SafetyCarPeriod::isLapAffected(int, const Lap& lap) const {
    return lap.overlaps(getAnnouncementTime(), endTime);
}

bool SafetyCarPeriod::coversPitStop(const PitStop& pitStop) const {
    return pitStop.overlaps(getAnnouncementTime(), endTime);
}

double SafetyCarPeriod::pitLossUnderEvent(double normalPitLoss) const {
    return normalPitLoss * pitLossFactor;
}

std::unique_ptr<RaceControlEvent> SafetyCarPeriod::clone() const {
    return std::make_unique<SafetyCarPeriod>(*this);
}
