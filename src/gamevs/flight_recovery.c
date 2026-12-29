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
    int field144, cruise;
    u8 pad14C[0x14];
    int red, shakeX, green, shakeY, blue;
    u8 pad174[0x1D4];
    short speedDelta[16];
    int speedLimit[24];
} VersusRecovery;

extern void stopSoundCue(int);
extern void queuePositionedSound(int *, int);
extern void updateActiveFlight(VersusRecovery *);

void updateFlightState10(VersusRecovery *obj, int slot) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int pitch __asm__("$4");
    register int divisor __asm__("$5");

    stopSoundCue(6);
    stopSoundCue(10);
    obj->rate = obj->cruise;
    value = obj->pitch;
    divisor = 360;
    __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
    value = value / divisor;
    temp = (value & 0xFFF) * 3;
    obj->pitch = (temp * 15) << 3;
    value = obj->yaw / divisor;
    temp = (value & 0xFFF) * 3;
    obj->yaw = (temp * 15) << 3;
    value = obj->roll / divisor;
    pitch = obj->pitch;
    temp = (value & 0xFFF) * 3;
    obj->roll = (temp * 15) << 3;
    temp = pitch - 0x5A000;
    value = 0xB3FFF;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    if ((unsigned)temp <= (unsigned)value) {
        temp = pitch / divisor;
        value = 0x800 - temp;
        temp = (value & 0xFFF) * 3;
        obj->pitch = (temp * 15) << 3;
        value = obj->yaw / divisor;
        value -= 0x800;
        temp = (value & 0xFFF) * 3;
        obj->yaw = (temp * 15) << 3;
        value = obj->roll / divisor;
        value -= 0x800;
        temp = (value & 0xFFF) * 3;
        obj->roll = (temp * 15) << 3;
    }
    temp = obj->pitch;
    value = 360;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    temp /= value;
    if ((unsigned)(temp - 0x1F0) < 33) obj->pitch = 0x2D000;
    else {
        value = (temp - 0x200) & 0xFFF;
        if (value < 0x800) obj->pitch -= 0x1680;
        else obj->pitch += 0x1680;
    }
    temp = obj->roll;
    obj->shakeX = 0;
    value = 0x165030;
    temp -= 0x17E8;
    obj->phase = 0;
    if ((unsigned)value < (unsigned)temp) obj->roll = 0;
    else {
        int roll;
        temp = obj->roll;
        if (temp < 0xB4000) roll = temp - 0x1680;
        else roll = *(volatile int *)&obj->roll + 0x1680; /* FAKE(expr): reload roll in the second branch */
        obj->roll = roll;
    }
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
