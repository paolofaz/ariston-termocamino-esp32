#include "poll_schedule.h"
#include "restart_schedule.h"
#include <cassert>
int main(){
    PollSchedule p;
    assert(p.due(0));
    p.completed(100,true);
    assert(!p.due(100));
    assert(p.remaining(100)==3600000);
    assert(!p.due(3600099));
    assert(p.due(3600100));
    p.completed(3600100,false);
    assert(!p.due(3900099));
    assert(p.due(3900100));
    p.completed(4000000,true);
    assert(p.due(7600000));
    p.completed(0xffffff00u,false);
    assert(!p.due(uint32_t(0xffffff00u+299999u)));
    assert(p.due(uint32_t(0xffffff00u+300000u)));
    RestartSchedule r;
    assert(!r.offlineDue(2000000));
    r.observeWifi(100,false);
    r.observeWifi(300100,false);
    assert(!r.offlineDue(100+RestartSchedule::OfflineMs-1));
    assert(r.offlineDue(100+RestartSchedule::OfflineMs));
    r.observeWifi(2000000,true);
    assert(!r.offlineDue(4000000));
    r.observeWifi(4000000,false);
    assert(!r.offlineDue(4000000));
    assert(r.offlineDue(4000000+RestartSchedule::OfflineMs));
    r.observeWifi(0,true);
    r.observeWifi(0xffffff00u,false);
    assert(!r.offlineDue(uint32_t(0xffffff00u+RestartSchedule::OfflineMs-1)));
    assert(r.offlineDue(uint32_t(0xffffff00u+RestartSchedule::OfflineMs)));
    const auto up=RestartSchedule::DailyMinUptimeMs;
    assert(!RestartSchedule::dailyDue(up-1,3,9));
    assert(!RestartSchedule::dailyDue(up,3,8));
    assert(RestartSchedule::dailyDue(up,3,9));
    assert(RestartSchedule::dailyDue(up,3,18));
    assert(!RestartSchedule::dailyDue(up,3,19));
    assert(!RestartSchedule::dailyDue(up,4,9));
}
