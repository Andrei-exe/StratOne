//
// Created by Andrei on 24-Nov-26.
//

#ifndef OOP_REDFLAG_H
#define OOP_REDFLAG_H
#include "Timing.h"
#include "RaceControlEvent.h"

class RedFlag : public RaceControlEvent {
    timing::timepoint restartTime;

    void printDetails(std::ostream& os) const override;
    bool isLapAffected(int driver, const Lap &lap) const override;
    bool coversPitStop(const PitStop &pitStop) const override;
    double pitLossUnderEvent(double normalPitLoss) const override;

public:
    RedFlag(timing::timepoint announcementTime_, int announcementLap_, const std::string& message_, timing::timepoint restartTime_);
    std::unique_ptr<RaceControlEvent> clone() const override;
};


#endif //OOP_REDFLAG_H
