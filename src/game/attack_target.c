#include "types.h"

typedef struct {
    int type, distance, index, parent, child, field14, target;
    int field1C, count, model, frame, field2C, active;
    u8 pad34[0x14];
    int x, y, z, field54, speed, pitch, yaw, roll;
    int field68, pitchDelta, yawDelta, rollDelta;
    u8 pad78[0x14];
    int aimPitch, aimYaw, aimRoll;
    u8 pad98[0x74];
    int state, field110, gain;
} AttackTracker;

extern AttackTracker *gFlightObjects[];
extern void updateFlightAngles(int *, int *);
typedef struct { int x, y, z; } TurretPoint;
typedef struct { int x, y, z; u8 padC[0x28]; int dx, dy, dz; } TurretTarget;
typedef struct { int min, max; } AttackLimit;
typedef struct { AttackLimit list[2][4]; } AttackLimits;
extern AttackLimits gAttackLimits;
extern TurretTarget gRangeOrigin;
extern void getTurretAngles(int *, TurretPoint *, int *);
extern int gDifficulty;

int checkAttackTarget(AttackTracker *obj, int index) {
    int result[2];
    TurretPoint target;
    AttackLimits limits = gAttackLimits;
    /* FAKE(asm): preserve the original offset and argument registers */
    register TurretTarget *origin __asm__("$4") = &gRangeOrigin;
    register int delta __asm__("$4");
    register int divisor __asm__("$2");
    register AttackLimit *range __asm__("$5");
    register int value __asm__("$3");
    register TurretPoint *point __asm__("$5");
    register int *angles __asm__("$6");
    register int *location __asm__("$4");
    register int *rotation __asm__("$4");
    register int *change __asm__("$5");
    register AttackTracker *parent __asm__("$2");
    register int resultValue __asm__("$2");
    __asm__("" : "=r"(origin) : "0"(origin)); /* FAKE(asm): preserve load and argument order */
    divisor = origin->dx;
    value = origin->x;
    divisor <<= 4;
    target.x = divisor + value;
    divisor = origin->dy;
    value = origin->y;
    divisor <<= 4;
    target.y = divisor + value;
    divisor = origin->dz;
    value = origin->z;
    divisor <<= 4;
    target.z = divisor + value;
    divisor = obj->aimPitch;
    point = &target;
    obj->pitch = divisor;
    divisor = obj->aimYaw;
    angles = result;
    location = &obj->x;
    __asm__("" : "=r"(point), "=r"(angles), "=r"(location) : "0"(point), "1"(angles), "2"(location)); /* FAKE(asm): preserve load and argument order */
    obj->roll = 0;
    obj->yaw = divisor;
    getTurretAngles(location, point, angles);
    obj->pitchDelta = result[0] << 7;
    divisor = result[1];
    rotation = &obj->pitch;
    change = &obj->pitchDelta;
    __asm__("" : "=r"(rotation), "=r"(change) : "0"(rotation), "1"(change)); /* FAKE(asm): preserve load and argument order */
    obj->yawDelta = divisor << 7;
    updateFlightAngles(rotation, change);
    if ((unsigned)(obj->pitch - 0x5A000) < 0xB4000) obj->pitch = 0;
    obj->aimPitch = obj->pitch;
    obj->aimYaw = obj->yaw;
    obj->aimRoll = obj->roll;
    parent = gFlightObjects[obj->parent];
    delta = obj->aimYaw;
    divisor = parent->yaw;
    delta -= divisor;
    divisor = 360;
    __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): retain hardware division */
    divisor = delta / divisor;
    value = gDifficulty;
    value ^= 2;
    value = (unsigned)value < 1;
    value <<= 5;
    delta = divisor & 4095;
    divisor = (index << 3) + value;
    value = (long)&limits;
    range = (AttackLimit *)(long)(value + divisor);
    __asm__("" : "=r"(range) : "0"(range)); /* FAKE(asm): preserve load and argument order */
    value = range->min;
    value = value < delta;
    resultValue = 0;
    if (value) resultValue = delta < range->max;
    return resultValue;
}
