//
// Created by Andrei on 08-Dec-26.
//

#include "BlueFlag.h"
#include "Lap.h"

BlueFlag::BlueFlag(timing::timepoint announcementTime_, int announcementLap_, const std::string &message_, int driverNumber_) :
    RaceControlEvent(announcementTime_, announcementLap_, message_),  driverNumber(driverNumber_) {}

bool BlueFlag::isLapAffected(int driver, const Lap &lap) const {
    return driverNumber == driver && lap.overlaps(getAnnouncementTime(), getAnnouncementTime());
}

std::unique_ptr<RaceControlEvent> BlueFlag::clone() const {
    return std::make_unique<BlueFlag>(*this);
}
