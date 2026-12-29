#include "types.h"

typedef struct {
    u8 pad00[0x18];
    int target;
    u8 pad1C[0x40];
    int pitch, yaw, roll, pad68;
    int dx, dy, dz;
    u8 pad78[0x14];
    int savedPitch, savedYaw, savedRoll;
} Maneuver;

extern void updateFlightAngles(int *, int *);

int setManeuverVelocity(Maneuver *obj) {
    obj->dy = 0x9000;
    updateFlightAngles(&obj->pitch, &obj->dx);
    obj->savedPitch = obj->pitch;
    obj->savedYaw = obj->yaw;
    obj->savedRoll = obj->roll;
    return 6;
}

int finishManeuver(void) {
    return 6;
}
