//
// Created by Andrei on 24-Nov-26.
//

#include "RaceControlEvent.h"

RaceControlEvent::RaceControlEvent(std::chrono::sys_time<std::chrono::microseconds> announcementTime_, int announcementLap_, const std::string &message_) :
    announcementTime(announcementTime_), announcementLap(announcementLap_), message(message_) {}

// Some events need extra information printed as opposed to others (which have everything necessary in the message from race control)
void RaceControlEvent::printDetails(std::ostream&) const {}

std::chrono::sys_time<std::chrono::microseconds> RaceControlEvent::getAnnouncementTime() const {
    return announcementTime;
}

double RaceControlEvent::secondsSinceAnnouncement(std::chrono::sys_time<std::chrono::microseconds> time) const {
    return std::chrono::duration<double>(time - getAnnouncementTime()).count();
}

double RaceControlEvent::adjustedPitLoss(const PitStop&, double normalPitLoss) const {
    return normalPitLoss;
}

std::ostream & operator<<(std::ostream &os, const RaceControlEvent &event) {
    os << "Lap " << event.announcementLap << ": " << event.message;
    event.printDetails(os);
    return os;
}
