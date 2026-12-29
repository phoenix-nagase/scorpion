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
    u8 pad134[0x1C];
    int red, shakeX, green, shakeY, blue;
} PlayerMotion;

extern void updateFlightAngles(int *, int *);
extern void updateActiveFlight(PlayerMotion *);
extern void finishPlayerFlight(PlayerMotion *);
extern int gAltitudeSpeedLimits[];
extern int gAltitudeStep, gPitchSector;
extern void readPlayerFlightInput(int);
extern void applyFlightTurn(PlayerMotion *);

void updateFlightState1(PlayerMotion *obj, int slot) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int *limit __asm__("$4");

    readPlayerFlightInput(slot);
    applyFlightTurn(obj);
    if (gPitchSector < 3) {
        value = obj->y;
        temp = gAltitudeStep;
        value = -value / temp;
        temp = (int)gAltitudeSpeedLimits;
        limit = (int *)((value << 2) + temp);
        temp = obj->rate;
        if (temp < 0) temp += 0x1FFFF;
        value = *limit;
        if (value < (temp >> 17)) {
            obj->state = 0;
            obj->shakeY = 0;
        }
    }
    updateFlightAngles(&obj->pitch, &obj->dx);
    obj->savedPitch = obj->pitch;
    obj->savedYaw = obj->yaw;
    obj->savedRoll = obj->roll;
    if (obj->health <= 0) {
        obj->state = 8;
    } else {
        updateActiveFlight(obj);
    }
    finishPlayerFlight(obj);
}
