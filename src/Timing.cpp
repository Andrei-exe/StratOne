//
// Created by Andrei on 01-Dec-26.
//

#include "Timing.h"
#include <cmath>
#include <format>

namespace {
    constexpr int msPerMinute = 60000;
    constexpr int msPerSecond = 1000;
}

bool timing::overlap(timepoint startTime1, timepoint endTime1, timepoint startTime2, timepoint endTime2) {
    return startTime1 < endTime2 && startTime2 < endTime1;
}

std::string timing::formatDuration(double seconds) {
    const long long milliseconds = std::llround(msPerSecond * seconds);
    const long long min = milliseconds / msPerMinute;
    const long long sec = milliseconds % msPerMinute / msPerSecond;
    const long long milis = milliseconds % msPerMinute % msPerSecond;

    return std::format("{}:{:02}.{:03}", min, sec, milis);
}

std::string timing::formatSeconds(double seconds) {
    return std::format("{:.3f}s", seconds);
}

std::chrono::microseconds timing::fromSeconds(double seconds) {
    return std::chrono::round<std::chrono::microseconds>(std::chrono::duration<double>(seconds));
}

double timing::secondsBetween(timepoint from, timepoint to) {
    return std::chrono::duration<double>(to - from).count();
}
