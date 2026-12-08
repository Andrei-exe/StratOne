//
// Created by Andrei on 01-Nov-26.
//

#include "Fuel.h"
#include "Exceptions.h"

Fuel::Fuel(double startFuelQty_, double secondsPerKg_) :
    startFuelQty(startFuelQty_), secondsPerKg(secondsPerKg_) {
    if (startFuelQty_ < 0) {
        throw InvalidDataError("negative start fuel quantity value: " + std::to_string(startFuelQty_));
    }
    if (secondsPerKg_ < 0) {
        throw InvalidDataError("negative seconds/kg value: " + std::to_string(secondsPerKg_));
    }
}

double Fuel::timeCost(int lapNr, int totalLaps) const {
    if (totalLaps <= 0) {
        return 0;
    }
    double kgFuelPerLap = startFuelQty / totalLaps;
    double fuelAtLapStart = startFuelQty - kgFuelPerLap * (lapNr - 1);
    return fuelAtLapStart * secondsPerKg;
}

std::ostream & operator<<(std::ostream &os, const Fuel &fuel) {
    os << "Fuel data: " << fuel.startFuelQty << " kg at start, " << fuel.secondsPerKg << "s/kg";
    return os;
}
