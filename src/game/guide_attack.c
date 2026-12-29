#include "types.h"

typedef struct {
    int type, distance, index, parent, child, field14, target;
    int field1C, count, model, frame, field2C, active;
    u8 pad34[0x14];
    int x, y, z, field54, speed, pitch, yaw, roll;
    int field68, pitchDelta, yawDelta, rollDelta;
    u8 pad78[0x14];
    int aimPitch, aimYaw, aimRoll;
    u8 pad98[0x74];
    int state, field110, gain;
} AttackTracker;

extern AttackTracker *gFlightObjects[];
extern void updateFlightAngles(int *, int *);
extern void getAimAngles(int *, int *, int *);

void guideAttack(AttackTracker *obj) {
    int result[2];
    /* FAKE(asm): preserve the original offset and argument registers */
    register int value __asm__("$2");
    register int gain __asm__("$3");
    register int pitch __asm__("$5");
    register int divisor __asm__("$4");
    register AttackTracker *other __asm__("$5");

    value = obj->target;
    obj->roll = obj->pitchDelta = obj->yawDelta = obj->rollDelta = 0;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    other = gFlightObjects[value];
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    getAimAngles(&obj->x, &other->x, result);
    if (result[1] > 1024 && result[1] < 2048) result[1] = ((result[1] - 1024) ^ 2047) - 1024;
    if (result[1] > 2048) result[1] -= 4096;
    value = result[0];
    gain = obj->gain;
    value *= gain;
    __asm__("nop" : : : "memory"); /* FAKE(asm): preserve the padding after mflo */
    gain = obj->gain;
    obj->pitchDelta = value;
    value = result[1];
    value *= gain;
    __asm__("nop"); /* FAKE(asm): preserve the padding after mflo */
    gain = obj->pitch;
    obj->yawDelta = value;
    if ((unsigned)(gain - 0x5A000) < 0xB4000) obj->pitch = 0;
    updateFlightAngles(&obj->pitch, &obj->pitchDelta);
    pitch = obj->pitch;
    gain = -0x5A000;
    value = 0xB3FFF;
    __asm__("" : "=r"(gain), "=r"(value) : "0"(gain), "1"(value)); /* FAKE(asm): preserve load and argument order */
    gain = pitch + gain;
    if ((unsigned)gain <= (unsigned)value) {
        divisor = 360;
        __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): retain hardware division */
        gain = pitch / divisor;
        value = (2048 - gain) & 4095;
        gain = (value << 1) + value;
        value = (gain << 4) - gain;
        obj->pitch = value << 3;
        value = obj->yaw / divisor;
        value = (value - 2048) & 4095;
        gain = (value << 1) + value;
        value = (gain << 4) - gain;
        obj->yaw = value << 3;
    }
    obj->aimPitch = obj->pitch;
    obj->aimYaw = obj->yaw;
    obj->aimRoll = obj->roll;
}
