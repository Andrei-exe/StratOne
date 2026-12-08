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
    bool isLapAffected(int driver, const Lap &lap) const override;
    bool coversPitStop(const PitStop &pitStop) const override;
    double pitLossUnderEvent(double normalPitLoss) const override;

public:
    SafetyCarPeriod(timing::timepoint announcementTime_, int announcementLap_, const std::string& message_, timing::timepoint endTime_);
    std::unique_ptr<RaceControlEvent> clone() const override;
};


#endif //OOP_SAFETYCARPERIOD_H
