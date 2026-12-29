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
extern int gControllerLayout;
extern void processFlightControl(PlayerMotion *, int);
extern void processAlternateFlightControl(PlayerMotion *);

void updateFlightState0(PlayerMotion *obj, int slot) {
    if (gControllerLayout) {
        processFlightControl(obj, slot);
        updateFlightAngles(&obj->pitch, &obj->dx);
    } else {
        processAlternateFlightControl(obj);
    }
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
