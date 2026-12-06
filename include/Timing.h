//
// Created by Andrei on 01-Dec-26.
//

#ifndef OOP_TIMING_H
#define OOP_TIMING_H
#include <chrono>

namespace timing {
    using timepoint = std::chrono::sys_time<std::chrono::microseconds>;
    bool overlap(timepoint startTime1, timepoint endTime1, timepoint startTime2, timepoint endTime2);
}

#endif //OOP_TIMING_H
