//
// Created by Andrei on 08-Dec-26.
//

#ifndef OOP_BLUEFLAG_H
#define OOP_BLUEFLAG_H
#include "RaceControlEvent.h"
#include "Timing.h"


class BlueFlag : public RaceControlEvent{
    int driverNumber;

    bool isLapAffected(int driver, const Lap &lap) const override;

public:
    BlueFlag(timing::timepoint announcementTime_, int announcementLap_, const std::string& message_, int driverNumber_);
    std::unique_ptr<RaceControlEvent> clone() const override;
};


#endif //OOP_BLUEFLAG_H
