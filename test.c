#include "control.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    Input x = {AUTO,480,500,true,true,true,true,1000,1000,500,501};
    assert(decide(x, STOP)==MIST);
    x.humidity=500;
    assert(decide(x,MIST)==MIST && decide(x,STOP)==STOP);
    x.humidity=520;
    assert(decide(x,MIST)==STOP);
    for (int m=AUTO;m<=REMOTE;++m) {
        x.mode=(Mode)m;
        x.water_ok=false; assert(decide(x,MIST)==LOW_WATER);
        x.water_ok=true; x.clarity_ok=false; assert(decide(x,MIST)==CLOUDY);
        x.clarity_ok=true; x.valid=false; assert(decide(x,MIST)==STALE);
        x.valid=true;
    }
    x.mode=TIMER; assert(decide(x,STOP)==MIST);
    x.now++; assert(decide(x,MIST)==STOP);
    x.mode=REMOTE; x.now=5500; x.sample_at=x.now;
    assert(decide(x,MIST)==STOP);
    x.now=10; x.sample_at=UINT32_MAX-20; x.command_at=UINT32_MAX-40;
    assert(decide(x,STOP)==MIST);
    x.now=3100; assert(decide(x,MIST)==STALE);
    puts("PASS: hysteresis, four-mode inhibits, expiry and tick rollover");
}
