#include "types.h"

typedef struct {
    int type, distance, index, parent, child, field14, target;
    int field1C, count, model, frame, field2C, active;
    u8 pad34[0x14];
    int x, y, z, field54, speed, pitch, yaw, roll;
    int field68, pitchDelta, yawDelta;
    u8 pad74[0x18];
    int aimPitch, aimYaw, aimRoll, field98;
    int savedPitch, savedYaw, savedRoll;
    u8 padA8[0x6C];
    int phase;
    u8 pad118[0x20];
    int timer, field13C, volleys;
} Turret;

typedef struct { int x, y, z; } TurretPoint;
typedef struct { int x, y, z; u8 padC[0x28]; int dx, dy, dz; } TurretTarget;
extern TurretTarget gRangeOrigin;
extern void getTurretAngles(int *, TurretPoint *, int *);
extern void updateFlightAngles(int *, int *);

void aimTurret(Turret *obj) {
    int result[2];
    TurretPoint target;
    /* FAKE(asm): hold the origin, lead and result pointer through the three products */
    register TurretTarget *origin __asm__("$4");
    register int lead __asm__("$5") = obj->distance;
    register int product __asm__("$2");
    register int *angles __asm__("$6") = result;
    if (lead < 0) lead += 255;
    origin = &gRangeOrigin;
    __asm__("" : "=r"(origin) : "0"(origin)); /* FAKE(asm): keep the base at the position fields */
    product = origin->dx;
    __asm__(""); /* FAKE(asm): retain load order */
    lead = (lead >> 8) + 18;
    product = lead * product;
    __asm__("nop"); /* FAKE(asm): keep the padding after mflo */
    target.x = product + origin->x;
    product = lead * origin->dy;
    __asm__("nop"); /* FAKE(asm): keep the padding after mflo */
    target.y = product + origin->y;
    product = lead * origin->dz;
    __asm__("nop"); /* FAKE(asm): keep the padding after mflo */
    target.z = product + origin->z;
    obj->pitch = obj->aimPitch;
    __asm__(""); /* FAKE(asm): retain load order */
    product = obj->aimYaw;
    __asm__(""); /* FAKE(asm): retain load order */
    obj->yaw = product;
    obj->roll = 0;
    getTurretAngles(&obj->x, &target, angles);
    if (result[1] > 1024 && result[1] < 2048) result[1] = ((result[1] - 1024) ^ 2047) - 1024;
    if (result[1] > 2048) result[1] -= 4096;
    obj->pitchDelta = result[0] << 7;
    obj->yawDelta = result[1] << 7;
    updateFlightAngles(&obj->pitch, &obj->pitchDelta);
    if ((unsigned)(obj->pitch - 0x5A000) < 0xB4000) obj->pitch = 0;
    obj->aimPitch = obj->pitch;
    obj->aimYaw = obj->yaw;
    obj->aimRoll = obj->roll;
    obj->pitch = obj->savedPitch;
    obj->roll = obj->savedRoll;
    if (obj->model == 64) obj->yaw = obj->aimYaw;
    else obj->yaw = obj->savedYaw;
}

extern void clearOutsideRange(Turret *, int);
extern void launchAlternate(Turret *);
extern int checkObjectHealth(Turret *);
extern int gDropEnabled;

void updateTurret(Turret *obj) {
    if (obj->distance < 0x3000) {
        switch (obj->phase) {
        case 0:
            obj->savedPitch = obj->pitch;
            obj->savedYaw = obj->yaw;
            obj->savedRoll = obj->roll;
            obj->timer = 5;
            obj->volleys = 0;
            obj->phase++;
            break;
        case 1:
            if (--obj->timer && gDropEnabled > 0) {
                launchAlternate(obj);
            } else {
                int phase;
                if (obj->model != 32 && ++obj->volleys >= 3) {
                    obj->timer = 70;
                    phase = obj->phase;
                    obj->volleys = 0;
                } else {
                    obj->timer = 16;
                    phase = obj->phase;
                }
                obj->phase = phase + 1;
            }
            aimTurret(obj);
            break;
        case 2:
            if (--obj->timer == 0) {
                obj->phase = 1;
                obj->timer = 5;
            }
            aimTurret(obj);
            break;
        }
    }
    if (!checkObjectHealth(obj)) clearOutsideRange(obj, 0xFF00000);
}
