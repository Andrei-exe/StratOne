//
// Created by Andrei on 24-Nov-26.
//

#ifndef OOP_SAFETYCARPERIOD_H
#define OOP_SAFETYCARPERIOD_H
#include "RaceControlEvent.h"

class SafetyCarPeriod : public RaceControlEvent {
    std::chrono::sys_time<std::chrono::microseconds> endTime;

    // A pit under a safety car takes about 55% of a pit under green flag
    static constexpr double pitLossFactor = 0.55;

    void printDetails(std::ostream& os) const override;

public:
    SafetyCarPeriod(std::chrono::sys_time<std::chrono::microseconds> announcementTime_, int announcementLap_, const std::string& message_, std::chrono::sys_time<std::chrono::microseconds> endTime_);
    bool affectsLap(int driverNumber, const Lap& lap) const override;
    double adjustedPitLoss(const PitStop& pitStop, double normalPitLoss) const override;
};


#endif //OOP_SAFETYCARPERIOD_H
