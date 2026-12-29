#include "aircraft.h"

typedef struct {
    int maximum, minimum;
    u8 pad08[0x1C];
} SpeedLimits;

extern SpeedLimits gSpeedLimits[];

void approachFlightSpeed(Aircraft *plane, int target) {
    if (plane->state == 3) {
        plane->acceleration = 4096;
    }
    if (__builtin_abs(plane->speed - target) <= 4096) {
        plane->speed = target;
        plane->acceleration = 0;
    } else {
        if (plane->speed > target) {
            plane->speed -= plane->acceleration;
        } else {
            plane->speed += plane->acceleration;
        }
        plane->acceleration += 8;
        if (plane->acceleration > 4096) {
            plane->acceleration = 4096;
        }
    }
    if (plane->speed < gSpeedLimits[plane->model].minimum) {
        plane->speed = gSpeedLimits[plane->model].minimum;
    } else if (plane->speed > gSpeedLimits[plane->model].maximum) {
        plane->speed = gSpeedLimits[plane->model].maximum;
    }
}
