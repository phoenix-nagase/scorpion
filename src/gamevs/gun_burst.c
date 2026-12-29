#include "types.h"

typedef struct { s16 x, y, z, pad; } ShortVector;
typedef struct { s32 x, y, z, pad; } Vector;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix;
typedef struct {
    int type, distance, index, parent;
    u8 pad10[0x14];
    int model, frame, field2C, active;
    u8 pad34[0x14];
    int x, y, z, field54, speed, pitch, yaw, roll, field68, dx, dy, dz, pad78;
    Vector velocity;
    u8 pad8C[0x94];
    int timer, field124;
} Shot;
typedef struct {
    int type, distance, index;
    u8 padC[0x3C];
    int x, y, z, field54, speed, pitch, yaw, roll;
    u8 pad68[0xD0];
    int ammo, timer;
    u8 pad140[0x7C];
    short playing, voice;
} VersusGunSource;

extern Matrix gDropMatrix, gVelocityMatrix;
extern Shot gSmallObjects[];
extern void SetTransMatrix(Matrix *), gsLoadRotation(Matrix *), RotTrans(ShortVector *, Vector *, int *);
extern Matrix *buildObjectRotation(ShortVector *, Matrix *);
extern void updateFlightAngles(int *, int *);
extern int findFreeSmallObject(void);
extern short gFlightSoundBank;
extern int playProgramVoice(int, int, int, int); /* PROTO: args[0..2] provide the three outgoing stack arguments */
extern void stopSoundVoice(int);

#define SHOT (*(Shot *)((char *)gSmallObjects + offset))

void updateFlightEffects(VersusGunSource *input, int player) {
    volatile int args[4]; /* FAKE(pad): pass volume and stereo levels at sp+16 through sp+24 */
    ShortVector rot;
    int flag;
    /* FAKE(asm): preserve the original register allocation */
    register int offset __asm__("$16");
    register int pointer __asm__("$17");
    register VersusGunSource *obj __asm__("$18") = input;
    register int slot __asm__("$19");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int angles __asm__("$4");
    register int delta __asm__("$5");
    register Matrix *m __asm__("$5");
    register ShortVector *v __asm__("$4");

    __asm__("" : "=r"(obj) : "0"(obj)); /* FAKE(asm): preserve load and argument order */
    if (obj->ammo) {
        obj->ammo--;
        if (--obj->timer) {
            if (!obj->playing) {
                args[0] = 106;
                temp = player ^ 1;
                value = temp * 5;
                temp = value << 2;
                args[1] = (value + temp) << 2;
                value = player * 5;
                temp = value << 2;
                args[2] = (value + temp) << 2;
                delta = 0;
                __asm__("" : "=r"(delta) : "0"(delta) : "memory"); /* FAKE(asm): reload object fields */
                angles = gFlightSoundBank;
                obj->voice = playProgramVoice(angles, delta, 1, 38);
            }
            obj->playing = 1;
        } else {
            stopSoundVoice(obj->voice);
            obj->playing = 0;
        }
        slot = findFreeSmallObject();
        __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
        if (slot < 0 || (obj->ammo & 3)) return;
        SetTransMatrix(&gDropMatrix);
        offset = slot * sizeof(Shot);
        SHOT.active = 1;
        SHOT.x = obj->x;
        SHOT.y = obj->y;
        SHOT.z = obj->z;
        SHOT.pitch = obj->pitch;
        SHOT.yaw = obj->yaw;
        SHOT.roll = obj->roll;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = SHOT.pitch;
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        rot.x = value / temp;
        rot.y = SHOT.yaw / temp;
        value = SHOT.roll / temp;
        m = &gVelocityMatrix;
        v = &rot;
        __asm__("" : "=r"(m), "=r"(v) : "0"(m), "1"(v)); /* FAKE(asm): preserve load and argument order */
        rot.z = value;
        buildObjectRotation(v, m);
        gsLoadRotation(&gVelocityMatrix);
        __asm__("nop" : : : "$30"); /* FAKE(asm): keep the delay slot and recompute the local vector address */
        rot.x = -4096;
        rot.y = 0x1C00;
        rot.z = 0x6F80;
        pointer = (int)&gSmallObjects[0].velocity;
        __asm__("" : "=r"(pointer) : "0"(pointer)); /* FAKE(asm): preserve load and argument order */
        v = &rot;
        __asm__("" : "=r"(v) : "0"(v)); /* FAKE(asm): preserve load and argument order */
        RotTrans(v, (Vector *)(offset + pointer), &flag);
        value = SHOT.velocity.x;
        temp = SHOT.x;
        SHOT.x = (value << 5) + temp;
        value = SHOT.velocity.y;
        temp = SHOT.y;
        SHOT.y = (value << 5) + temp;
        value = SHOT.velocity.z;
        temp = SHOT.z;
        SHOT.dz = 0;
        SHOT.z = (value << 5) + temp;
        SHOT.dx = 4096;
        SHOT.dy = 4096;
        temp = obj->speed;
        pointer -= 0x7C;
        offset += pointer;
        if (temp < 0) temp += 255;
        temp >>= 8;
        value = temp + 0x12C000;
        ((Shot *)offset)->speed = value;
        temp = 0x1FFFFF;
        if (value > temp) gSmallObjects[slot].speed = temp;
        offset = slot * sizeof(Shot);
        angles = (int)&gSmallObjects[0].pitch;
        __asm__("" : "=r"(angles) : "0"(angles)); /* FAKE(asm): preserve load and argument order */
        delta = angles + 16;
        updateFlightAngles((int *)(offset + angles), (int *)(offset + delta));
        SHOT.parent = obj->index;
        SHOT.model = obj->type;
    }
}
