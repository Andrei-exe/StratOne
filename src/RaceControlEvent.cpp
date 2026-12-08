//
// Created by Andrei on 24-Nov-26.
//

#include "RaceControlEvent.h"

RaceControlEvent::RaceControlEvent(std::chrono::sys_time<std::chrono::microseconds> announcementTime_, int announcementLap_, const std::string &message_) :
    announcementTime(announcementTime_), announcementLap(announcementLap_), message(message_) {}

// Some events need extra information printed as opposed to others (which have everything necessary in the message from race control)
void RaceControlEvent::printDetails(std::ostream&) const {}

// By default an event doesn't cover stops (e.g. track limits)
bool RaceControlEvent::coversPitStop(const PitStop&) const {
    return false;
}

// By default an event doesn't affect stops (e.g. track limits)
double RaceControlEvent::pitLossUnderEvent(double normalPitLoss) const {
    return normalPitLoss;
}

std::chrono::sys_time<std::chrono::microseconds> RaceControlEvent::getAnnouncementTime() const {
    return announcementTime;
}

double RaceControlEvent::secondsSinceAnnouncement(std::chrono::sys_time<std::chrono::microseconds> time) const {
    return std::chrono::duration<double>(time - getAnnouncementTime()).count();
}

bool RaceControlEvent::affectsLap(int driverNumber, const Lap &lap) const {
    return isLapAffected(driverNumber, lap);
}

double RaceControlEvent::adjustedPitLoss(const PitStop& pitStop, double normalPitLoss) const {
    if (!coversPitStop(pitStop)) {
        return normalPitLoss;
    }
    return pitLossUnderEvent(normalPitLoss);
}

std::ostream & operator<<(std::ostream &os, const RaceControlEvent &event) {
    os << "Lap " << event.announcementLap << ": " << event.message;
    event.printDetails(os);
    return os;
}
