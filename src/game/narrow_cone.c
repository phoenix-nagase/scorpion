#include "types.h"

typedef struct { int x, y, z; } AimPoint;
typedef struct { u8 pad00[0x48]; AimPoint position; } AimObject;
typedef struct { int pitch, yaw; } AimAngles;
extern void getAimAngles(AimPoint *, AimPoint *, AimAngles *);

int isWithinNarrowCone(AimObject *a, AimObject *b) {
    AimAngles angles;
    register int result __asm__("$2"); /* FAKE(asm): preserve the result register across the bounds check */
    getAimAngles(&a->position, &b->position, &angles);
    result = 0;
    if (__builtin_abs(angles.pitch) <= 136) {
        result = __builtin_abs(angles.yaw) <= 136;
    }
    return result;
}
