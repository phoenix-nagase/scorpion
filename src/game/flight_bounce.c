#include "types.h"

typedef struct {
    u8 pad00[0x44];
    int health, x, y, z, field54, speed, pitch, yaw, roll, field68;
    int dx, dy, dz;
    u8 pad78[0x14];
    int savedPitch, savedYaw, savedRoll;
    u8 pad98[0x74];
    int state;
    int field110, phase, timer, field11C, height;
    u8 pad124[0xC];
    int rate;
    u8 pad134[0xC];
    int amplitude, field144, field148, direction;
    int red, shakeX, green, shakeY, blue, nextRate;
} TurnMotion;

extern void updateFlightAngles(int *, int *);
extern int gRollAngle;
extern int lookupCosQ12(int);
extern int lookupSinQ12(int);

extern int gFlightProbePoints[];
extern int checkFlightTerrain(int *, int *, int, int *);
extern int checkFlightObstacles(int *, int *, int, int *);

void updateFlightState3(TurnMotion *src, int slot) {
    int hit[4];
    /* FAKE(asm): preserve the original register allocation */
    register TurnMotion *obj __asm__("$16") = src;
    register int *pos __asm__("$18");
    register int mask __asm__("$19");
    register int *table __asm__("$5");
    register int i __asm__("$17");
    register int angle __asm__("$4");
    register int value __asm__("$2");
    register int temp __asm__("$3");

    value = obj->pitch;
    value -= 0x5A000;
    temp = 0xB3FFF;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    temp = (unsigned)temp < (unsigned)value;
    if (!temp) {
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = obj->roll / temp;
        value += 0x800;
    } else {
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = obj->roll / temp;
    }
    gRollAngle = value & 0xFFF;
    switch (obj->direction) {
    case 1: gRollAngle = (gRollAngle + 0x800) & 0xFFF; break;
    case 2: gRollAngle = (gRollAngle - 0x400) & 0xFFF; break;
    case 3: gRollAngle = (gRollAngle + 0x400) & 0xFFF; break;
    }
    i = 0;
    value = lookupCosQ12(gRollAngle);
    angle = gRollAngle;
    obj->dx = -(value << 3);
    obj->dy = lookupSinQ12(angle) << 3;
    pos = &obj->x;
    mask = 15;
    __asm__("" : "=r"(mask) : "0"(mask)); /* FAKE(asm): preserve load and argument order */
    do {
        table = gFlightProbePoints;
        value = checkFlightTerrain(pos, table, 3, hit) & 15;
        if (value == mask) {
            table = gFlightProbePoints;
            value = checkFlightObstacles(pos, table, 3, hit) & 15;
            if (value == mask) break;
        }
        updateFlightAngles(&obj->pitch, &obj->dx);
    } while (++i < 4);
    value = lookupCosQ12(gRollAngle);
    temp = -2;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value /= temp;
    angle = gRollAngle;
    obj->shakeX = value;
    value = lookupSinQ12(angle);
    temp = ((unsigned)value >> 31) + value;
    obj->rate = obj->nextRate;
    obj->savedPitch = obj->pitch;
    obj->savedYaw = obj->yaw;
    value = obj->roll;
    obj->shakeY = temp >> 1;
    obj->direction = 0;
    obj->nextRate = 0;
    obj->state = 0;
    obj->savedRoll = value;
}
