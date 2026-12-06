//
// Created by Andrei on 01-Nov-26.
//

#ifndef OOP_PITSTOP_H
#define OOP_PITSTOP_H
#include <ostream>
#include "Timing.h"


class PitStop {
    int inLap;
    double pitlaneDuration;
    double stopDuration;
    timing::timepoint pitExit;

public:
    PitStop(int inLap_, double pitlaneDuration_, double stopDuration_, timing::timepoint pitExit_);

    double getPitLaneDuration() const;
    bool hasStopTime() const;
    bool isFasterThan(const PitStop& pitstop) const;
    int getInLap() const;
    bool overlaps(timing::timepoint startTime, timing::timepoint endTime) const;

    friend std::ostream& operator<<(std::ostream& os, const PitStop& pitStop);
};


#endif //OOP_PITSTOP_H
