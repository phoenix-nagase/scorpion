#include "types.h"

typedef struct {
    int type, pad04[8], model, id, field2C, active, field34, field38, field3C, field40;
    int health, x, y, z, field54, speed, pitch, yaw, roll;
    u8 pad68[0x24];
    int savedPitch, savedYaw, savedRoll;
    u8 pad98[0xC8];
    int field160, field164, field168, field16C;
} MissionEntry;

extern int gFlightScale, gMissionHealth[];
extern void clearMissionState(MissionEntry *), initMissionBehavior(MissionEntry *, int);
extern void computeVelocity(int *), selectManeuver(MissionEntry *, int);
extern void setMissionParameters(MissionEntry *, int, int, int, int);

void initMissionObject(MissionEntry *src, int model, int behavior, int id, int x, int y, int z, int yaw) {
    /* FAKE(asm): preserve the original register allocation */
    register MissionEntry *obj __asm__("$16") = src;
    register int index __asm__("$17") = model;
    register int mode __asm__("$19") = behavior;
    register int px __asm__("$20") = x;
    register int py __asm__("$21") = y;
    register int pz __asm__("$22") = z;
    register int angle __asm__("$23") = yaw;
    register int slot __asm__("$18") = id;
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register MissionEntry *a __asm__("$4");
    register int b __asm__("$5");

    clearMissionState(src);
    obj->active = 1;
    value = gFlightScale;
    temp = 1250;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value <<= 12;
    temp = value / temp;
    a = obj;
    if (temp < 0) temp += 15;
    temp >>= 4;
    value = temp * 3;
    value <<= 13;
    temp = 240;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value /= temp;
    temp = 1;
    obj->type = temp;
    obj->model = index;
    obj->speed = value;
    value = index << 2;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    value = *(int *)((int)gMissionHealth + value);
    b = mode;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    obj->id = slot;
    obj->field34 = temp;
    obj->field3C = 0;
    obj->field38 = temp;
    obj->field160 = 0;
    obj->health = value;
    initMissionBehavior(a, b);
    value = px << 12;
    obj->x = value;
    value = py << 12;
    obj->y = value;
    value = pz << 12;
    obj->z = value;
    obj->pitch = 0;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    value = obj->pitch;
    obj->yaw = angle;
    obj->savedPitch = value;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    value = obj->yaw;
    obj->roll = 0;
    obj->savedYaw = value;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    value = obj->roll;
    a = (MissionEntry *)&obj->x;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    obj->savedRoll = value;
    computeVelocity((int *)a);
    selectManeuver(obj, 0);
    obj->field164 = 0;
    obj->field168 = 0;
    obj->field16C = 0;
    setMissionParameters(obj, 0, 0, 0, 0);
}
