#ifndef SMARTMIST_CONTROL_H
#define SMARTMIST_CONTROL_H
#include <stdbool.h>
#include <stdint.h>
typedef enum { OFF, AUTO, MANUAL, TIMER, REMOTE } Mode;
typedef struct {
    Mode mode;
    int humidity, target;  // tenths of one percent RH
    bool valid, water_ok, clarity_ok, request;
    uint32_t now, sample_at, command_at, duration_ms;
} Input;
typedef enum { STOP, MIST, LOW_WATER, CLOUDY, STALE, INVALID } Output;
Output decide(Input in, Output previous);
#endif
