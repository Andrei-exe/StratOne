//
// Created by Andrei on 27-Oct-26.
//

#include "Lap.h"
#include "Exceptions.h"

Lap::Lap(int number_, double duration_, std::chrono::sys_time<std::chrono::microseconds> startTime_, std::array<double, 3> sectors_, int speedTrap_, bool isPitOutLap_) :
    number(number_), duration(duration_), startTime(startTime_), sectors(sectors_), speedTrap(speedTrap_), isPitOutLap(isPitOutLap_), fuelPenalty(0), affectedByRaceControlEvent(false) {
    if (number_ < 1) {
        throw InvalidDataError("Invalid lap number " + std::to_string(number_));
    }
    if (duration_ < 0) {
        throw InvalidDataError("Negative duration for lap " + std::to_string(number_) + ": " + std::to_string(duration_));
    }
    for (std::size_t i = 0; i < sectors_.size(); i++) {
        if (sectors_[i] < 0) {
            throw InvalidDataError("Negative duration for sector " + std::to_string(i + 1) + " in lap " + std::to_string(number_) + ": " + std::to_string(sectors_[i]));
        }
    }
}

int Lap::getLapNumber() const {
    return number;
}

double Lap::getLapDuration() const {
    return duration;
}

double Lap::getSector(int i) const {
    return sectors.at(i);
}

int Lap::getSpeedTrap() const {
    return speedTrap;
}

bool Lap::isRepresentative() const {
    return !isPitOutLap && duration > 0 && !affectedByRaceControlEvent;
}

bool Lap::isFasterThan(const Lap &otherLap) const {
    if (duration < otherLap.duration) {
        return true;
    }
    return false;
}

bool Lap::hasStartTime() const {
    if (startTime != std::chrono::sys_time<std::chrono::microseconds>{}) {
        return true;
    }
    return false;
}

void Lap::applyFuelCorrection(const Fuel &fuel, int totalLaps) {
    fuelPenalty = fuel.timeCost(number, totalLaps);
}

double Lap::fuelCorrectedDuration() const {
    return duration - fuelPenalty;
}

std::chrono::sys_time<std::chrono::microseconds> Lap::endTime() const {
    const std::chrono::microseconds elapsedTime = std::chrono::round<std::chrono::microseconds>(std::chrono::duration<double>(duration));
    return startTime + elapsedTime;

}

bool Lap::overlaps(timing::timepoint start, timing::timepoint end) const {
    if (!hasStartTime()) {
        return false;
    }
    return timing::overlap(startTime, endTime(), start, end);
}

void Lap::markAffectedByRaceControlEvent() {
    affectedByRaceControlEvent = true;
}

std::ostream& operator<<(std::ostream& os, const Lap& lap) {
    os << "Lap " << lap.number << ": " << timing::formatDuration(lap.duration) << " | " << "Speed trap: " << lap.speedTrap << " km/h";
    if (lap.isPitOutLap) {
        os << " (Pit out lap)";
    }
    return os;
}
