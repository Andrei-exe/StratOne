//
// Created by Andrei on 01-Dec-26.
//

#ifndef OOP_TIMING_H
#define OOP_TIMING_H
#include <chrono>
#include <string>

namespace timing {
    using timepoint = std::chrono::sys_time<std::chrono::microseconds>;
    bool overlap(timepoint startTime1, timepoint endTime1, timepoint startTime2, timepoint endTime2);
    std::string formatDuration(double seconds);
    std::string formatSeconds(double seconds);
    std::chrono::microseconds fromSeconds(double seconds);
    double secondsBetween(timepoint from, timepoint to);
}

#endif //OOP_TIMING_H
