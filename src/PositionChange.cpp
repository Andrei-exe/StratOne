//
// Created by Andrei on 02-Nov-26.
//

#include "PositionChange.h"

PositionChange::PositionChange(const std::string &acronym_, int startPosition_, int finishPosition_) :
    acronym(acronym_), startPosition(startPosition_), finishPosition(finishPosition_) {}

int PositionChange::positionsGained() const {
    return startPosition - finishPosition;
}

std::vector<std::string> PositionChange::tableHeader() {
    return {"Driver", "Started", "Finished", "Gain/Loss"};
}

std::vector<std::string> PositionChange::tableRow() const {
    const int posGain = positionsGained();
    std::string change;
    if (posGain > 0) {
        change = "+" + std::to_string(posGain);
    } else if (posGain < 0) {
        change = std::to_string(posGain);
    } else {
        change = "=";
    }
    return {acronym, "P" + std::to_string(startPosition), "P" + std::to_string(finishPosition), change};
}

std::ostream &operator<<(std::ostream &os, const PositionChange &positionChange) {
    const std::vector<std::string> pos = positionChange.tableRow();
    os << pos[0] << " " << pos[1] << " -> " << pos[2] << " (" << pos[3] << ")";
    return os;
}
