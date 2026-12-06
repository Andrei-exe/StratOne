//
// Created by Andrei on 24-Nov-26.
//

#ifndef OOP_REDFLAG_H
#define OOP_REDFLAG_H
#include <chrono>
#include "RaceControlEvent.h"

class RedFlag : public RaceControlEvent {
    std::chrono::sys_time<std::chrono::microseconds> restartTime;

    void printDetails(std::ostream& os) const override;

public:
    RedFlag(std::chrono::sys_time<std::chrono::microseconds> announcementTime_, int announcementLap_, const std::string& message_, std::chrono::sys_time<std::chrono::microseconds> restartTime_);
    bool affectsLap(int driverNumber, const Lap& lap) const override;
    double adjustedPitLoss(const PitStop& pitStop, double normalPitLoss) const override;
    std::unique_ptr<RaceControlEvent> clone() const override;
};


#endif //OOP_REDFLAG_H
