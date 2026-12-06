//
// Created by Andrei on 01-Nov-26.
//

#include "PitStop.h"

PitStop::PitStop(int inLap_, double pitlaneDuration_, double stopDuration_, timing::timepoint pitExit_) :
    inLap(inLap_), pitlaneDuration(pitlaneDuration_), stopDuration(stopDuration_), pitExit(pitExit_) {}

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
