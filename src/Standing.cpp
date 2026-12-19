//
// Created by Andrei on 02-Nov-26.
//

#include "Standing.h"
#include "Timing.h"

Standing::Standing(const std::string &acronym_, int position_, double gapToLeader_) :
    acronym(acronym_), position(position_), gapToLeader(gapToLeader_) {}

std::vector<std::string> Standing::tableHeader() {
    return {"Pos", "Driver", "Gap"};
}

std::vector<std::string> Standing::tableRow() const {
    std::string gap;
    if (position == 1) {
        gap = "Leader";
    } else {
        gap = "+" + timing::formatSeconds(gapToLeader);
    }
    return {"P" + std::to_string(position), acronym, gap};
}

std::ostream &operator<<(std::ostream &os, const Standing &standing) {
    const std::vector<std::string> row = standing.tableRow();
    for (std::size_t i = 0; i < row.size(); ++i) {
        if (i != 0) {
            os << " ";
        }
        os << row[i];
    }
    return os;
}
