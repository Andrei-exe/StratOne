//
// Created by Andrei on 01-Dec-26.
//

#include "Timing.h"

bool timing::overlap(timepoint startTime1, timepoint endTime1, timepoint startTime2, timepoint endTime2) {
    return startTime1 < endTime2 && startTime2 < endTime1;
}
