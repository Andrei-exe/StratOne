//
// Created by Andrei on 24-Nov-26.
//

#ifndef OOP_RACECONTROLEVENT_H
#define OOP_RACECONTROLEVENT_H
#include <chrono>
#include <string>
#include <ostream>
#include <memory>

class Lap;
class PitStop;

class RaceControlEvent {
    std::chrono::sys_time<std::chrono::microseconds> announcementTime;
    int announcementLap;
    std::string message;

    virtual void printDetails(std::ostream& os) const;

protected:
    RaceControlEvent(std::chrono::sys_time<std::chrono::microseconds> announcementTime_, int announcementLap_, const std::string& message_);
    std::chrono::sys_time<std::chrono::microseconds> getAnnouncementTime() const;
    double secondsSinceAnnouncement(std::chrono::sys_time<std::chrono::microseconds> time) const;

public:
    virtual ~RaceControlEvent() = default;
    virtual std::unique_ptr<RaceControlEvent> clone() const = 0;

    virtual bool affectsLap(int driverNumber, const Lap& lap) const = 0;
    virtual double adjustedPitLoss(const PitStop& pitStop, double normalPitLoss) const;
    friend std::ostream& operator<<(std::ostream& os, const RaceControlEvent& event);
};


#endif //OOP_RACECONTROLEVENT_H
