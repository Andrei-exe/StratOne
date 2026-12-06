//
// Created by Andrei on 24-Nov-26.
//

#ifndef OOP_TRACKLIMITSDELETION_H
#define OOP_TRACKLIMITSDELETION_H
#include "RaceControlEvent.h"

class TrackLimitsDeletion : public RaceControlEvent {
    int driverNumber;
    int deletedLapNumber;

public:
    TrackLimitsDeletion(std::chrono::sys_time<std::chrono::microseconds> announcementTime_, int announcementLap_, const std::string& message_, int driverNumber_, int deletedLapNumber_);
    bool affectsLap(int driver, const Lap& lap) const override;
    std::unique_ptr<RaceControlEvent> clone() const override;
};


#endif //OOP_TRACKLIMITSDELETION_H
