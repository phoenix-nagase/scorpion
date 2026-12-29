#include "types.h"

typedef struct {
    int type, distance, index, parent, child, field14, target;
    int field1C, count, model, frame, field2C, active;
    u8 pad34[0x14];
    int x, y, z, field54, speed, pitch, yaw, roll;
    u8 pad68[0x14];
    int dx, dy, dz, field88;
    int aimPitch, aimYaw, aimRoll;
    u8 pad98[0x74];
    int state;
    u8 pad110[0x28];
    int timer;
    u8 pad13C[0x2C];
    int acceleration, rate;
} WingObject;

extern int gRangeOrigin[];
extern int gRangeOriginY;
extern int gViewMode;
extern int biosRand(void);
extern void computeVelocity(int *);

void updateWingObject(WingObject *obj) {
    /* FAKE(asm): preserve pointer and coordinate registers through the two random samples */
    register int *angles __asm__("$17");
    register int *coord __asm__("$5");
    register int *velocity __asm__("$3");
    register int *base __asm__("$4");
    register int offset __asm__("$4");
    register int value __asm__("$2");
    register int amount __asm__("$3");

    switch (obj->state) {
    case 0:
        if (gViewMode < 5) break;
        angles = &gRangeOrigin[5];
        __asm__("" : "=r"(angles) : "0"(angles)); /* FAKE(asm): preserve the reference coordinate loads */
        if (angles[0]) break;
        obj->state++;
        __asm__("" : : : "memory"); /* FAKE(asm): preserve the reference coordinate loads */
        obj->pitch = angles[0];
        value = angles[1];
        obj->roll = 0;
        obj->yaw = value;
        value = biosRand();
        coord = angles - 5;
        offset = value;
        velocity = angles + 8;
        if (offset < 0) offset += 8191;
        value = offset >> 13;
        offset = value;
        if (value < 0) value += 3;
        value = (value >> 2) << 2;
        amount = *velocity;
        value = offset - value + 5;
        value *= amount;
        __asm__("nop"); /* FAKE(asm): retain padding after mflo */
        obj->x = value + *coord;
        obj->y = gRangeOriginY + 0xC0000;
        value = biosRand();
        coord = &gRangeOrigin[2];
        __asm__("" : "=r"(coord) : "0"(coord)); /* FAKE(asm): preserve the reference coordinate loads */
        offset = value;
        velocity = coord + 13;
        if (offset < 0) offset += 8191;
        value = offset >> 13;
        offset = value;
        if (value < 0) value += 3;
        value = (value >> 2) << 2;
        amount = *velocity;
        value = offset - value + 5;
        value *= amount;
        __asm__("nop"); /* FAKE(asm): retain padding after mflo */
        obj->z = value + *coord;
        obj->speed = 0x30000;
        break;
    case 1:
        value = obj->y;
        amount = 0x40000;
        base = &gRangeOrigin[1];
        __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve the reference coordinate loads */
        value += amount;
        obj->pitch = (value - base[0]) >> 4;
        if (obj->pitch < 1024) {
            obj->pitch = base[4];
            obj->yaw = base[5];
        }
        base = &obj->x;
        if (obj->pitch > 0x8000) obj->pitch = 0x8000;
        obj->aimPitch = obj->pitch;
        obj->aimYaw = obj->yaw;
        obj->aimRoll = obj->roll;
        computeVelocity(base);
        base = &gRangeOrigin[13];
        __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve the reference coordinate loads */
        obj->x += base[0];
        obj->y += obj->dy;
        obj->z += base[2];
        if (obj->pitch == 0) {
            value = obj->state;
            obj->rate = 0;
            obj->state = value + 1;
            obj->timer = 90;
            obj->acceleration = -384;
            obj->dx = base[0];
            obj->dy = base[1];
            obj->dz = base[2];
        }
        break;
    case 2:
        if (obj->model < 9) {
            if (--obj->timer > 0) {
                if (obj->roll > 0x4000) obj->acceleration = -384;
                if (obj->roll < -0x4000) obj->acceleration = 384;
                value = obj->rate;
                amount = obj->acceleration;
                value += amount;
                amount = obj->roll;
                obj->rate = value;
                amount += value;
                obj->roll = amount;
            } else if (__builtin_abs(obj->roll) > 1024) {
                if (obj->roll > 0) obj->roll -= 0x900;
                else obj->roll += 0x900;
            } else obj->roll = 0;
        }
        obj->x += obj->dx;
        obj->y += obj->dy;
        obj->z += obj->dz;
        break;
    }
}
