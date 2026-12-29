#include "types.h"

typedef struct { int x, y, z; } AimPoint;
typedef struct { u8 pad00[0x48]; AimPoint position; } AimObject;
typedef struct { int pitch, yaw; } AimAngles;
extern void getAimAngles(AimPoint *, AimPoint *, AimAngles *);

int isWithinAimCone(AimObject *a, AimObject *b) {
    AimAngles angles;
    register int result __asm__("$2"); /* FAKE(asm): preserve the result register across the bounds check */
    getAimAngles(&a->position, &b->position, &angles);
    result = 0;
    if (__builtin_abs(angles.pitch) <= 272) {
        result = __builtin_abs(angles.yaw) <= 272;
    }
    return result;
}

int checkAimLimits(AimObject *a, AimObject *b, int minYaw, int maxPitch) {
    AimAngles angles;
    register int result __asm__("$2"); /* FAKE(asm): preserve the result register across the bounds check */
    getAimAngles(&a->position, &b->position, &angles);
    result = angles.yaw;
    minYaw = minYaw < result;
    result = 0;
    if (minYaw) {
        result = angles.pitch < maxPitch;
    }
    return result;
}
