#include "types.h"

typedef struct {
    u8 pad00[0x44];
    int health, x, y, z, field54, speed, pitch, yaw, roll, field68;
    int dx, dy, dz;
    u8 pad78[0x14];
    int savedPitch, savedYaw, savedRoll;
    u8 pad98[0x74];
    int state;
    u8 pad110[0xC];
    int phase, timer, field124, height, control;
    u8 pad130[0x10];
    int rate;
    u8 pad144[0xC];
    int amplitude, field154, field158, direction;
    int red, shakeX, green, shakeY, blue, nextRate;
    int crashTimer, pad17C[5], spin, pad194[5], impact, pad1AC[5], fatal;
} CollisionFlight;

extern int gPitchSector, gRollAngle, gFlightProbePoints[];
int checkFlightObstacles(int *, int *, int, int *);
void spawnGlow(int, int, int);
void queuePositionedSound(int *, int);

void updateActiveFlight(CollisionFlight *obj) {
    int hit[4];
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int tmp __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int pitch __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int kind __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int sector __asm__("$18"); /* FAKE(asm): preserve register allocation */

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    sector = checkFlightObstacles(&obj->x, gFlightProbePoints, 3, hit);
    __asm__("" : "=r"(sector) : "0"(sector)); /* FAKE(asm): preserve load and argument order */
    kind = sector & 15;
    sector = (sector & 0xF0) >> 4;
    if (kind == 15)
        return;
    if (obj->fatal)
        obj->health = 0;
    else
        obj->health -= 50;
    if (obj->health <= 0) {
        obj->state = 8;
        obj->impact = kind;
        __asm__ volatile("" : : : "$2", "memory"); /* FAKE(asm): reload object fields */
        obj->crashTimer = 0;
        switch (kind) {
        case 0: obj->spin = 1024; break;
        case 1: obj->spin = 40960; break;
        case 2: obj->spin = -40960; break;
        }
        return;
    }
    pitch = obj->pitch;
    tmp = -0x5A000;
    value = 0xB3FFF;
    tmp += pitch;
    value = (unsigned)value < (unsigned)tmp;
    if (!value) {
        value = 360;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        value = pitch / value;
        value = (value - 1024) & 4095;
        if (value < 0) value += 1023;
        tmp = 360;
        __asm__("" : "=r"(tmp) : "0"(tmp)); /* FAKE(asm): preserve load and argument order */
        gPitchSector = (value >> 10) ^ 1;
        value = obj->roll / tmp;
        value += 2048;
    } else {
        tmp = 360;
        __asm__("" : "=r"(tmp) : "0"(tmp)); /* FAKE(asm): preserve load and argument order */
        value = obj->pitch / tmp;
        value = (value + 1024) & 4095;
        if (value < 0) value += 1023;
        tmp = 360;
        __asm__("" : "=r"(tmp) : "0"(tmp)); /* FAKE(asm): preserve load and argument order */
        gPitchSector = value >> 10;
        value = obj->roll / tmp;
    }
    gRollAngle = value & 4095;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    spawnGlow(hit[0], hit[1], hit[2]);
    obj->state = 3;
    value = obj->rate;
    obj->rate = 0;
    obj->phase = 0;
    __asm__ volatile("" : : : "$4", "$5", "memory"); /* FAKE(asm): reload object fields */
    obj->nextRate = value;
    queuePositionedSound(&obj->x, 26);
    switch (kind) {
    case 0:
        if (sector == 15)
            obj->direction = gPitchSector;
        else
            obj->direction = sector;
        break;
    case 1:
        obj->direction = sector == 15 ? 2 : 1;
        break;
    case 2:
        obj->direction = sector == 15 ? 3 : 1;
        break;
    }
}
