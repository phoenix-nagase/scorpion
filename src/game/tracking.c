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

extern Maneuver *gFlightObjects[];
extern int findOpponent(Maneuver *, int *);
extern void aimAtObject(Maneuver *, Maneuver *);
extern void prepareTracking(Maneuver *, Maneuver *);
extern int updateTracking(Maneuver *, Maneuver *);

int aimAtOpponent(Maneuver *obj) {
    int i, result;
    findOpponent(obj, &i);
    if (i >= 0) {
        aimAtObject(obj, gFlightObjects[i]);
        result = 6;
    } else {
        result = 2;
    }
    return result;
}

int trackOpponent(Maneuver *obj) {
    int i, result;
    findOpponent(obj, &i);
    if (i >= 0) {
        prepareTracking(obj, gFlightObjects[i]);
        result = updateTracking(obj, gFlightObjects[i]) | 1;
    } else {
        result = 3;
    }
    return result;
}

int trackTarget(Maneuver *obj) {
    int result;
    if (obj->target >= 0) {
        result = updateTracking(obj, gFlightObjects[obj->target]) | 1;
    } else {
        result = 2;
    }
    return result;
}
