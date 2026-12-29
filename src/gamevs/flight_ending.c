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
    u8 padVoice[0x44];
    short engine, wind;
} VersusFlightAudio;

extern void updateFlightAngles(int *, int *);
extern void updateActiveFlight(VersusFlightAudio *);
extern void queuePositionedSound(int *, int);
extern void applyFlightTurn(VersusFlightAudio *);
extern void readFlightEndingInput(int);

void updateFlightState9(VersusFlightAudio *obj, int slot) {
    readFlightEndingInput(slot);
    applyFlightTurn(obj);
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
}
