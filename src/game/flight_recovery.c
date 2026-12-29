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
    int field134, cruise;
    u8 pad13C[0x14];
    int red, shakeX, green, shakeY, blue;
} Recovery;

extern void stopSoundCue(int);
extern void finishPlayerFlight(Recovery *);

void updateFlightState10(Recovery *obj, int slot) {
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
    if (obj->y > -0x3000000) {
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
        obj->shakeX = 0;
        obj->phase = 0;
    } else {
        value = obj->pitch;
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value /= temp;
        temp = value & 0xFFF;
        if ((unsigned)(temp - 16) > 0xFE0) {
            obj->pitch = 0;
        } else if (temp < 0x800) {
            value = temp < 0xC0;
            if (value) {
                obj->shakeX -= 360;
                if (obj->shakeX < 360) obj->shakeX = 360;
            } else {
                obj->shakeX += 360;
                if (obj->shakeX > 0x1680) obj->shakeX = 0x1680;
            }
            obj->pitch -= obj->shakeX;
        } else {
            value = temp < 0xF41;
            if (!value) {
                obj->shakeX -= 360;
                if (obj->shakeX < 360) obj->shakeX = 360;
            } else {
                obj->shakeX += 360;
                if (obj->shakeX > 0x1680) obj->shakeX = 0x1680;
            }
            obj->pitch += obj->shakeX;
        }
    }
    temp = obj->roll;
    value = 0x165030;
    temp -= 0x17E8;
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
    {
        /* FAKE(asm): put the player in the argument register before storing roll */
        register Recovery *target __asm__("$4");
        value = obj->roll;
        target = obj;
        obj->savedRoll = value;
        finishPlayerFlight(target);
    }
}
