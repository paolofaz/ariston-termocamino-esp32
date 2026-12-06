#pragma once
#include <stdint.h>

// Main-loop-only timers, independent of recovery AP retries and wall-clock changes.
class RestartSchedule {
    uint32_t offlineSince_=0;
    bool offline_=false;
public:
    static constexpr uint32_t OfflineMs=30u*60u*1000u;
    static constexpr uint32_t DailyMinUptimeMs=10u*60u*1000u;
    void observeWifi(uint32_t now,bool connected){
        if(connected){offline_=false;return;}
        if(!offline_){offline_=true;offlineSince_=now;}
    }
    bool offlineDue(uint32_t now) const {
        return offline_ && uint32_t(now-offlineSince_)>=OfflineMs;
    }
    // Ten-minute window to allow work to finish; minimum uptime prevents a
    // second reboot within that window, without writing flash every night.
    static bool dailyDue(uint32_t uptime,int hour,int minute){
        return uptime>=DailyMinUptimeMs && hour==3 && minute>=9 && minute<19;
    }
};
