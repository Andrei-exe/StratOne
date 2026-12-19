//
// Created by Andrei on 17-Nov-26.
//

#include "PitDuel.h"

#include "Timing.h"

PitDuel::PitDuel(const std::string &firstPitterAcronym_, const std::string &directRivalAcronym_, int firstPitterInLap_, int directRivalInLap_, double gapToRivalBeforeStop_, double gapToRivalAfterStop_) :
    firstPitterAcronym(firstPitterAcronym_), directRivalAcronym(directRivalAcronym_), firstPitterInLap(firstPitterInLap_), directRivalInLap(directRivalInLap_),
    gapToRivalBeforeStop(gapToRivalBeforeStop_), gapToRivalAfterStop(gapToRivalAfterStop_) {}

double PitDuel::attackerGap(double gap) const {
    if (isUndercut()) {
        return gap;
    }
    return -gap;
}

std::vector<std::string> PitDuel::tableHeader() {
    return {"Lap", "Attacker", "Type", "Defender", "Result", "Stops", "Gap before", "Gap after"};
}

std::vector<std::string> PitDuel::tableRow() const {
    std::string attackerAcronym, defenderAcronym, attackType, outcome;
    int attackerInLap, defenderInLap;
    if (isUndercut()) {
        attackerAcronym = firstPitterAcronym;
        defenderAcronym = directRivalAcronym;
        attackType = "undercut";
        attackerInLap = firstPitterInLap;
        defenderInLap = directRivalInLap;
    } else {
        attackerAcronym = directRivalAcronym;
        defenderAcronym = firstPitterAcronym;
        attackType = "overcut";
        attackerInLap = directRivalInLap;
        defenderInLap = firstPitterInLap;
    }

    if (worked()) {
        outcome = "worked";
    } else {
        outcome = "failed";
    }

    return {
        std::to_string(firstPitterInLap), attackerAcronym, attackType, defenderAcronym,
        outcome, std::to_string(attackerInLap) + " vs " + std::to_string(defenderInLap),
        timing::formatSeconds(attackerGap(gapToRivalBeforeStop)), timing::formatSeconds(attackerGap(gapToRivalAfterStop))
    };
}

bool PitDuel::isUndercut() const {
    if (gapToRivalBeforeStop < 0) {
        return true;
    }
    return false;
}

bool PitDuel::worked() const {
    if ((gapToRivalBeforeStop < 0 && gapToRivalAfterStop > 0) || (gapToRivalBeforeStop > 0 && gapToRivalAfterStop < 0)) {
        return true;
    }
    return false;
}

bool PitDuel::isEarlierThan(const PitDuel &duel) const {
    return firstPitterInLap < duel.firstPitterInLap;
}

std::ostream & operator<<(std::ostream &os, const PitDuel &pitDuel) {
    const std::vector<std::string> pos = pitDuel.tableRow();
    os << "Lap " << pos[0] << ": " << pos[1] << " " << pos[2] << " on " << pos[3] << " (stops " << pos[5] << "), gap " << pos[6] << " -> " << pos[7] << ", " << pos[4];

    return os;
}
