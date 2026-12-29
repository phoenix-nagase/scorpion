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
    u8 pad144[0x1C];
    int red, shakeX, green, shakeY, blue;
    u8 pad174[0x1D4];
    short speedDelta[16];
    int speedLimit[24];
} VersusPlayerMotion;

extern void updateFlightAngles(int *, int *);
extern void updateActiveFlight(VersusPlayerMotion *);
extern void finishPlayerFlight(VersusPlayerMotion *);
extern void queuePositionedSound(int *, int);
extern int gAltitudeStep, gPitchSector;
extern void readPlayerFlightInput(int);
extern void applyFlightTurn(VersusPlayerMotion *);

void updateFlightState1(VersusPlayerMotion *obj, int slot) {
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
        temp = obj->rate;
        value = (value << 2) + (int)obj;
        limit = (int *)(value + 0x368);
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
        queuePositionedSound(&obj->x, 5);
    } else {
        updateActiveFlight(obj);
    }
    finishPlayerFlight(obj);
}
