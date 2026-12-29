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
    u8 padVoice[0x44];
    short engine, wind;
} FlightAudio;

extern short gFlightBank;
extern int setVoicePitch(); /* PROTO: preserve the untruncated pitch argument */
extern void setScaledVoiceVolume(int, int, int);
extern void updateFlightAngles(int *, int *);
extern void updateActiveFlight(FlightAudio *);
extern void applyFlightTurn(FlightAudio *);
extern void readFlightEndingInput(int);

void updateFlightState9(FlightAudio *obj, int slot) {
    /* FAKE(asm): preserve the original register allocation */
    register int voice __asm__("$4");
    readFlightEndingInput(slot);
    applyFlightTurn(obj);
    updateFlightAngles(&obj->pitch, &obj->dx);
    obj->savedPitch = obj->pitch;
    obj->savedYaw = obj->yaw;
    obj->savedRoll = obj->roll;
    if (obj->health <= 0) {
        obj->state = 8;
    } else {
        updateActiveFlight(obj);
    }
    voice = obj->engine;
    __asm__("" : "=r"(voice) : "0"(voice)); /* FAKE(asm): preserve load and argument order */
    setScaledVoiceVolume(voice, 0, 0);
    voice = obj->wind;
    setVoicePitch(voice, gFlightBank, 0, 40, 106,
                  __builtin_abs(obj->shakeX) / 1024 + 40,
                  __builtin_abs(obj->shakeX / 8) & 127);
}
