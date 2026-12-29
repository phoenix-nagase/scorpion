#include "types.h"

typedef struct {
    int type, distance, index, parent, child, field14, target;
    int field1C, count, model, frame, field2C, active;
    u8 pad34[0x10];
    int health, x, y, z, field54, speed, pitch, yaw, roll;
    u8 pad68[0x14];
    int dx, dy, dz, field88;
    int aimPitch, aimYaw, aimRoll, field98;
    int lastX, lastY, lastZ;
    u8 padA8[0x64];
    int state, range, gain, trackingGain;
    u8 pad11C[0x1C];
    int timer;
} Missile;

extern Missile *gFlightObjects[];
extern int gTrailFrame;
extern void computeVelocity(int *);
extern void queuePositionedSound(int *, int);
extern void guideAttack(Missile *);
extern void createFlash(int *);
extern int checkMissileHit(Missile *);
extern void createObjectTrail(Missile *);
extern int getTerrainHeight(int *);
extern void releaseLinkedObject(Missile *);

void updateGuidedMissile(Missile *source) {
    volatile int d[3]; /* FAKE(pad): keep the distance components on the stack */
    /* FAKE(asm): preserve the state and argument registers */
    register Missile *obj __asm__("$17") = source;
    register int *pos __asm__("$16");
    register int value __asm__("$2");
    register int tmp __asm__("$3");
    register int arg __asm__("$4");
    register int sum __asm__("$5");
    register int *point __asm__("$4");
    register Missile *recipient __asm__("$4");
    register Missile *tracked __asm__("$3");
    register Missile *other __asm__("$2");
    __asm__("" : "=r"(obj) : "0"(obj)); /* FAKE(asm): preserve load and argument order */
    {
        static void *const states[] = {
            &&launch, &&accelerate, &&track, &&release, &&launchScripted, &&trackScripted
        };
        tmp = obj->state;
        value = 5;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        if ((unsigned)tmp > (unsigned)value) return;
        value = tmp << 2;
        goto **(void **)((char *)states + value); /* FAKE(goto): reproduce the indexed state dispatch */
    }
launch:
    obj->frame = 257;
    obj->aimPitch = obj->pitch;
    obj->aimYaw = obj->yaw;
    value = obj->roll;
    pos = &obj->x;
    point = pos;
    __asm__("" : "=r"(point) : "0"(point)); /* FAKE(asm): preserve load and argument order */
    obj->aimRoll = value;
    computeVelocity(point);
    obj->lastX = obj->x;
    obj->lastY = obj->y;
    value = obj->z;
    obj->health = 0;
    obj->lastZ = value;
    value = obj->state;
    point = pos;
    sum = 7;
    __asm__("" : "=r"(point), "=r"(sum) : "0"(point), "1"(sum)); /* FAKE(asm): preserve load and argument order */
    obj->state = value + 1;
    obj->type = 2;
    obj->timer = 5;
    queuePositionedSound(point, sum);
    obj->gain = 128;
    return;
accelerate:
    pos = &obj->x;
    if (obj->target >= 0) {
        tracked = gFlightObjects[obj->target];
        value = obj->index;
        recipient = obj;
        __asm__("" : "=r"(recipient) : "0"(recipient)); /* FAKE(asm): preserve load and argument order */
        tracked->child = value;
        guideAttack(recipient);
    }
    computeVelocity(pos);
    obj->x += obj->dx;
    obj->y += obj->dy;
    value = obj->z;
    tmp = obj->dz;
    value += tmp;
    tmp = gTrailFrame;
    obj->z = value;
    value = (unsigned)tmp >> 31;
    value += tmp;
    value = (value >> 1) << 1;
    if (tmp == value) createFlash(pos);
    value = obj->speed;
    tmp = 0x11C000;
    value += 0x1654;
    obj->speed = value;
    if (value > tmp) obj->speed = tmp;
    if (--obj->timer == 0) {
        obj->state++;
        obj->range = 0x7FFFFFF;
        obj->timer = 20;
        obj->gain = obj->trackingGain;
    }
    return;
track:
    value = obj->speed;
    tmp = 0x11C000;
    value += 0x1654;
    obj->speed = value;
    if (value > tmp) obj->speed = tmp;
    if (obj->target >= 0) {
        tracked = gFlightObjects[obj->target];
        value = obj->index;
        recipient = obj;
        __asm__("" : "=r"(recipient) : "0"(recipient)); /* FAKE(asm): preserve load and argument order */
        tracked->child = value;
        guideAttack(recipient);
    }
    computeVelocity(&obj->x);
    obj->x += obj->dx;
    obj->y += obj->dy;
    obj->z += obj->dz;
    other = gFlightObjects[obj->parent];
    sum = other->x;
    value = obj->x;
    sum -= value;
    sum >>= 13;
    d[0] = sum;
    sum *= sum;
    __asm__("nop" : : : "memory"); /* FAKE(asm): retain padding after mflo */
    other = gFlightObjects[obj->parent];
    tmp = other->y;
    value = obj->y;
    tmp -= value;
    tmp >>= 13;
    d[1] = tmp;
    tmp *= tmp;
    __asm__("nop" : : : "memory"); /* FAKE(asm): retain padding after mflo */
    other = gFlightObjects[obj->parent];
    arg = obj->z;
    value = other->z;
    value = (value - arg) >> 13;
    d[2] = value;
    value *= value;
    __asm__("nop"); /* FAKE(asm): retain padding after mflo */
    sum += tmp;
    sum += value;
    if (sum > 0x3200000) {
        obj->state = 3;
    } else if (checkMissileHit(obj) >= 0) {
        createObjectTrail(obj);
        obj->state = 3;
    } else {
        point = &obj->x;
        value = getTerrainHeight(point);
        tmp = obj->y;
        value <<= 12;
        tmp = tmp < value;
        recipient = obj;
        if (!tmp) {
            obj->x -= obj->dx * 5;
            obj->y -= obj->dy * 5;
            obj->z -= obj->dz * 5;
            createObjectTrail(recipient);
            __asm__("" : "=r"(obj) : "0"(obj)); /* FAKE(asm): preserve load and argument order */
            queuePositionedSound(&obj->x, 26);
            obj->state = 3;
        } else {
            tmp = gTrailFrame;
            value = (unsigned)tmp >> 31;
            value += tmp;
            value = (value >> 1) << 1;
            if (tmp == value) createFlash(&obj->x);
        }
    }
    if (obj->target >= 0) {
        tmp = gFlightObjects[obj->target]->x;
        value = obj->x;
        tmp -= value;
        if (tmp < 0) tmp += 4095;
        d[0] = tmp >> 12;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        tmp = gFlightObjects[obj->target]->y;
        value = obj->y;
        tmp -= value;
        if (tmp < 0) tmp += 4095;
        d[1] = tmp >> 12;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        tmp = gFlightObjects[obj->target]->z;
        value = obj->z;
        tmp -= value;
        if (tmp < 0) tmp += 4095;
        value = d[0];
        sum = value * value;
        __asm__("nop"); /* FAKE(asm): retain padding after mflo */
        value = d[1];
        value *= value;
        __asm__("nop"); /* FAKE(asm): retain padding after mflo */
        tmp >>= 12;
        sum += value;
        value = tmp * tmp;
        __asm__("nop"); /* FAKE(asm): retain padding after mflo */
        d[2] = tmp;
        sum += value;
        if (obj->range < sum && --obj->timer == 0) obj->state = 3;
        obj->range = sum;
    }
    obj->lastX = obj->x;
    obj->lastY = obj->y;
    obj->lastZ = obj->z;
    return;
release:
    releaseLinkedObject(obj);
    return;
launchScripted:
    obj->frame = 257;
    obj->aimPitch = obj->pitch;
    obj->aimYaw = obj->yaw;
    value = obj->roll;
    pos = &obj->x;
    point = pos;
    __asm__("" : "=r"(point) : "0"(point)); /* FAKE(asm): preserve load and argument order */
    obj->aimRoll = value;
    computeVelocity(point);
    obj->lastX = obj->x;
    obj->lastY = obj->y;
    obj->lastZ = obj->z;
    value = obj->state;
    point = pos;
    sum = 7;
    __asm__("" : "=r"(point), "=r"(sum) : "0"(point), "1"(sum)); /* FAKE(asm): preserve load and argument order */
    obj->state = value + 1;
    queuePositionedSound(point, sum);
    obj->target = 0;
    obj->gain = 256;
    return;
trackScripted:
    tracked = gFlightObjects[0];
    value = obj->index;
    recipient = obj;
    __asm__("" : "=r"(recipient) : "0"(recipient)); /* FAKE(asm): preserve load and argument order */
    tracked->child = value;
    guideAttack(recipient);
    pos = &obj->x;
    computeVelocity(pos);
    obj->x += obj->dx;
    obj->y += obj->dy;
    value = obj->z;
    tmp = obj->dz;
    value += tmp;
    tmp = gTrailFrame;
    obj->z = value;
    value = (unsigned)tmp >> 31;
    value += tmp;
    value = (value >> 1) << 1;
    if (tmp == value) createFlash(pos);
    if (checkMissileHit(obj) >= 0) {
        createObjectTrail(obj);
        obj->state = 3;
        gFlightObjects[0]->health = 0;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        gFlightObjects[0]->pitch = gFlightObjects[0]->aimPitch = -0x2D000;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        gFlightObjects[0]->yaw = gFlightObjects[0]->aimYaw = 0;
    } else {
        obj->lastX = obj->x;
        obj->lastY = obj->y;
        obj->lastZ = obj->z;
    }
    return;
}
