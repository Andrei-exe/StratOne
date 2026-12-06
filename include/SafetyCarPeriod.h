//
// Created by Andrei on 24-Nov-26.
//

#ifndef OOP_SAFETYCARPERIOD_H
#define OOP_SAFETYCARPERIOD_H
#include "RaceControlEvent.h"
#include "Timing.h"

class SafetyCarPeriod : public RaceControlEvent {
    timing::timepoint endTime;

    // A pit under a safety car takes about 55% of a pit under green flag
    static constexpr double pitLossFactor = 0.55;

    void printDetails(std::ostream& os) const override;

public:
    SafetyCarPeriod(timing::timepoint announcementTime_, int announcementLap_, const std::string& message_, timing::timepoint endTime_);
    bool affectsLap(int driverNumber, const Lap& lap) const override;
    //double adjustedPitLoss(const PitStop& pitStop, double normalPitLoss) const override;
    std::unique_ptr<RaceControlEvent> clone() const override;
};


#endif //OOP_SAFETYCARPERIOD_H
