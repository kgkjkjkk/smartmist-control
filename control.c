#include "control.h"

Output decide(Input x, Output previous) {
    if (!x.water_ok) return LOW_WATER;
    if (!x.clarity_ok) return CLOUDY;
    if (!x.valid || x.now - x.sample_at > 3000u) return STALE;
    if (x.humidity < 0 || x.humidity > 1000 ||
        x.target < 300 || x.target > 650) return INVALID;
    switch (x.mode) {
    case OFF: return STOP;
    case AUTO:
        if (x.humidity <= x.target - 20) return MIST;
        if (x.humidity >= x.target + 20) return STOP;
        return previous == MIST ? MIST : STOP;
    case MANUAL: return x.request ? MIST : STOP;
    case TIMER:
        return x.request && x.duration_ms <= 3600000u &&
               x.now - x.command_at < x.duration_ms ? MIST : STOP;
    case REMOTE:
        return x.request && x.now - x.command_at < 5000u ? MIST : STOP;
    default: return INVALID;
    }
}
