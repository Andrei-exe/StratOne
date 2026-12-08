//
// Created by Andrei on 01-Nov-26.
//

#include "PitStop.h"
#include "Exceptions.h"

PitStop::PitStop(int inLap_, double pitlaneDuration_, double stopDuration_, timing::timepoint pitExit_) :
    inLap(inLap_), pitlaneDuration(pitlaneDuration_), stopDuration(stopDuration_), pitExit(pitExit_) {
    if (inLap_ < 1) {
        throw InvalidDataError("invalid in lap value: " + std::to_string(inLap_));
    }
    if (pitlaneDuration_ < 0) {
        throw InvalidDataError("negative pitlane duration: " + std::to_string(pitlaneDuration_));
    }
    if (stopDuration_ < 0) {
        throw InvalidDataError("negative stop duration: " + std::to_string(stopDuration_));
    }
}

double PitStop::getPitLaneDuration() const {
    return pitlaneDuration;
}

bool PitStop::hasStopTime() const {
    if (stopDuration > 0) {
        return true;
    }
    return false;
}

bool PitStop::isFasterThan(const PitStop &pitstop) const {
    if (stopDuration < pitstop.stopDuration) {
        return true;
    }
    return false;
}

int PitStop::getInLap() const {
    return inLap;
}

bool PitStop::overlaps(timing::timepoint startTime, timing::timepoint endTime) const {
    if (pitExit == timing::timepoint{}) {
        return false;
    }
    timing::timepoint inTime = pitExit - std::chrono::round<std::chrono::microseconds>(std::chrono::duration<double>(pitlaneDuration));
    return timing::overlap(inTime, pitExit, startTime, endTime);
}

std::ostream &operator<<(std::ostream &os, const PitStop &pitStop) {
    os << "Pitted on lap " << pitStop.inLap << ": time in pits " << pitStop.pitlaneDuration << "s";
    if (pitStop.stopDuration > 0) {
        os << ", stop duration " << pitStop.stopDuration << "s";
    }
    else {
        os << ", stop duration -";
    }
    return os;
}
