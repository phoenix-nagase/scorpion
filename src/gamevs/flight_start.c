#include "types.h"

typedef struct {
    u8 pad00[0x28];
    int frame;
    u8 pad2C[0x18];
    int health, x, y, z, field54, speed, pitch, yaw, roll, field68;
    int dx, dy, dz;
    u8 pad78[0x14];
    int savedPitch, savedYaw, savedRoll;
    int field98, vx, vy, vz;
    u8 padA8[0x64];
    int state;
    int field110, field114, step;
    int phase, timer, field124, height, control;
    u8 pad130[0x10];
    int rate;
    u8 pad144[0xC];
    int amplitude, field154, field158, direction;
    int red, shakeX, green, shakeY, blue, nextRate;
    int spin;
    u8 padSpin[0x14];
    int drift;
    u8 padVoice[0x24];
    short engine, wind;
    u8 pad1BC[0x18C];
    short speedDelta[16];
    int speedLimit[24];
} StartFlight;

extern int gStartPlayer;
extern int gStartSpeed;
extern void updateFlightAngles(int *, int *);
extern void finishPlayerFlight(StartFlight *);

void updateFlightState4(StartFlight *obj, int slot) {
    static void *const states[] = { &&init, &&accelerate, &&turn, &&wait, &&climb, &&slow };
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int speed __asm__("$4");

    temp = obj->step;
    obj->vx = obj->vy = obj->vz = 0;
    obj->dz = 0;
    obj->dy = 0;
    value = 5;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    obj->dx = 0;
    if ((unsigned)temp > (unsigned)value) goto done; /* FAKE(goto): share the flight update tail */
    value = temp << 2;
    goto **(void **)((char *)states + value); /* FAKE(goto): reproduce the indexed state dispatch */
init:
    value = gStartPlayer;
    if (!value) {
        value = obj->step;
        obj->phase = 0;
        obj->step = value + 1;
    } else if (slot != value - 1) {
        __asm__("");        obj->step = 3; /* FAKE(asm): preserve load and argument order */
        obj->phase = 0;
    } else {
        obj->step = 5;
        obj->phase = 3;
    }
    goto done; /* FAKE(goto): share the flight update tail */
accelerate:
    if (obj->phase > 180) {
        value = obj->step;
        obj->phase = 0;
        obj->step = value + 1;
    }
    obj->rate += 0x60000;
    if (obj->rate > 0x3800000) obj->rate = 0x3800000;
    goto done; /* FAKE(goto): share the flight update tail */
turn:
    temp = obj->rate;
    speed = gStartSpeed;
    temp -= 0x60000;
    obj->rate = temp;
    value = (speed * 3) << 13;
    if (temp < value) obj->rate = value;
    if (obj->phase > 100) {
        obj->shakeY -= 0x100;
        if (obj->shakeY < 0) obj->shakeY = 0;
    } else {
        obj->shakeY += 0x100;
        if (obj->shakeY > 0x2000) obj->shakeY = 0x2000;
    }
    obj->vy += obj->shakeY;
    value = obj->pitch;
    value -= 0x5A000;
    temp = 0xB3FFF;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    temp = (unsigned)temp < (unsigned)value;
    if (!temp) {
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = obj->shakeY / temp;
        value = (value - 0x800) & 0xFFF;
        temp = value * 9;
        value = (temp * 15) << 6;
    } else {
        temp = obj->shakeY;
        value = (temp * 3) << 3;
    }
    obj->roll = value;
    if (!obj->shakeY) {
        obj->step = 0;
        obj->state = 0;
    }
    updateFlightAngles(&obj->savedPitch, &obj->vx);
    updateFlightAngles(&obj->pitch, &obj->dx);
    obj->yaw = obj->savedYaw;
    goto done; /* FAKE(goto): share the flight update tail */
wait:
    if (obj->phase > 120) {
        value = obj->step;
        obj->phase = 0;
        obj->step = value + 1;
    }
    if (obj->phase > 100) {
        obj->rate -= 0x60000;
        if (obj->rate < 0x1C00000) obj->rate = 0x1C00000;
    }
    goto done; /* FAKE(goto): share the flight update tail */
climb:
    if (obj->phase > 90) {
        obj->shakeX -= 0x100;
        if (obj->shakeX < 0) obj->shakeX = 0;
        temp = obj->rate;
        speed = gStartSpeed;
        temp += 0x60000;
        obj->rate = temp;
        value = (speed * 3) << 13;
        if (temp > value) obj->rate = value;
    } else {
        obj->shakeX += 0x100;
        if (obj->shakeX > 0x2000) obj->shakeX = 0x2000;
        obj->rate -= 0x60000;
        if (obj->rate < 0x1C00000) obj->rate = 0x1C00000;
    }
    obj->dx += obj->shakeX;
    if (!obj->shakeX) {
        if (obj->roll > 0x6E000) {
            obj->direction -= 0x400;
            if (obj->direction < 0) {
                obj->direction = 0;
                obj->step = 0;
                obj->state = 0;
            }
        } else {
            obj->direction += 0x400;
            if (obj->direction > 0x6000) obj->direction = 0x6000;
        }
        obj->dz += obj->direction;
    }
    updateFlightAngles(&obj->pitch, &obj->dx);
    obj->savedPitch = obj->pitch;
    obj->savedYaw = obj->yaw;
    obj->savedRoll = obj->roll;
    goto done; /* FAKE(goto): share the flight update tail */
slow:
    if (obj->phase > 240) {
        temp = obj->rate;
        speed = gStartSpeed;
        temp += 0x60000;
        obj->rate = temp;
        value = (speed * 3) << 13;
        if (temp > value) obj->rate = value;
    } else {
        obj->rate -= 0x60000;
        if (obj->rate < 0x1C00000) obj->rate = 0x1C00000;
    }
    if (obj->phase > 300) {
        obj->step = 0;
        obj->state = 0;
    }
done:
    finishPlayerFlight(obj);
}
