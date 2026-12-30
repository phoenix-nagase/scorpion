#include "types.h"

typedef struct {
    int pad00[9], model, pad28[2], active, pad34[4], health;
    int x, y, z, pad54[2], pitch, yaw, roll, pad68;
    int dPitch, dYaw, dRoll, pad78[2], spin, pad84[36], state, pad118[8], timer;
} Wreck;

extern int gPilotRollRates[], gVelocityMatrix[], gDropMatrix[];
extern void buildObjectRotation(s16 *, int *), gsLoadRotation(int *), SetTransMatrix(int *);
extern void RotTrans(s16 *, int *, int *);
extern void createTrail(int *, int), stopSoundCue(int), queuePositionedSound(int *, int);
extern void updateFlightAngles(int *, int *);
extern int biosRand(void);

int doMissionActionOne(Wreck *source) {
    /* FAKE(asm): preserve the original register allocation */
    register s16 *vec __asm__("$16");
    register Wreck *p __asm__("$17") = source;
    register int result __asm__("$18");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    int pos[4];
    s16 offset[4];
    int flags[2];

    temp = p->state;
    result = 0;
    switch (temp) {
    case 0:
        p->timer = 90;
        p->dPitch = p->dYaw = 0;
        temp = biosRand();
        if (temp < 0) temp += 16383;
        temp >>= 14;
        value = (unsigned)temp >> 31;
        value = temp + value;
        value >>= 1;
        value <<= 1;
        if (temp != value) {
            value = p->model;
            temp = (value << 3) + value;
            temp <<= 2;
            value = *(int *)((int)gPilotRollRates + temp);
            p->dRoll = value;
        } else {
            value = p->model;
            temp = (value << 3) + value;
            temp <<= 2;
            value = *(int *)((int)gPilotRollRates + temp);
            p->dRoll = -value;
        }
        p->dPitch = -1024;
        p->state++;
        /* fall through */
    case 1:
        value = p->timer;
        temp = 12;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        temp = value % temp;
        switch (temp) {
        case 0:
            a = (int)pos;
            __asm__("" : : "r"(a)); /* FAKE(asm): preserve load and argument order */
            pos[0] = p->x;
            pos[1] = p->y;
            value = p->z;
            b = 12288;
            __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
            pos[2] = value;
            createTrail((int *)a, b);
            __asm__(""); /* FAKE(asm): preserve load and argument order */
            goto sound; /* FAKE(goto): preserve the shared control path */
        case 4:
            value = p->pitch;
            temp = 360;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            offset[0] = value / temp;
            offset[1] = p->yaw / temp;
            value = p->roll / temp;
            vec = offset;
            b = (int)gVelocityMatrix;
            a = (int)vec;
            __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
            offset[2] = value;
            buildObjectRotation((s16 *)a, (int *)b);
            a = (int)gVelocityMatrix;
            gsLoadRotation((int *)a);
            SetTransMatrix(gDropMatrix);
            offset[1] = 0;
            offset[2] = 0;
            offset[0] = 100;
            RotTrans(vec, pos, flags);
            __asm__(""); /* FAKE(asm): preserve load and argument order */
            goto trail; /* FAKE(goto): preserve the shared control path */
        case 8:
            value = p->pitch;
            temp = 360;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            offset[0] = value / temp;
            offset[1] = p->yaw / temp;
            value = p->roll / temp;
            vec = offset;
            b = (int)gVelocityMatrix;
            a = (int)vec;
            __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
            offset[2] = value;
            buildObjectRotation((s16 *)a, (int *)b);
            a = (int)gVelocityMatrix;
            gsLoadRotation((int *)a);
            SetTransMatrix(gDropMatrix);
            offset[1] = 0;
            offset[2] = 0;
            offset[0] = -100;
            RotTrans(vec, pos, flags + 1);
trail:
            temp = pos[0];
            a = pos[1];
            b = pos[2];
            temp <<= 12;
            pos[0] = temp;
            a <<= 12;
            pos[1] = a;
            b <<= 12;
            pos[2] = b;
            value = p->x;
            temp += value;
            pos[0] = temp;
            value = p->y;
            a += value;
            pos[1] = a;
            value = p->z;
            a = (int)pos;
            __asm__("" : : "r"(a)); /* FAKE(asm): preserve load and argument order */
            b += value;
            pos[2] = b;
            createTrail((int *)a, 8192);
sound:
            stopSoundCue(5);
            queuePositionedSound(&p->x, 5);
        }
        if (p->timer < 51) p->spin += 768;
        updateFlightAngles(&p->pitch, &p->dPitch);
        result |= 8;
        if (p->timer == 10) {
            pos[0] = p->x;
            pos[1] = p->y;
            value = p->z;
            a = (int)pos;
            b = 28672;
            __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
            pos[2] = value;
            createTrail((int *)a, b);
            stopSoundCue(5);
            queuePositionedSound(&p->x, 5);
        }
        if (!p->timer) p->state++;
        p->timer--;
        break;
    case 2:
        a = (int)pos;
        value = p->x;
        p->active = 0;
        pos[0] = value;
        pos[1] = p->y;
        value = p->z;
        b = 32768;
        __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
        pos[2] = value;
        createTrail((int *)a, b);
        stopSoundCue(5);
        queuePositionedSound(&p->x, 5);
        p->dRoll = p->dPitch = 0;
        return 0;
    }
    return result | 1;
}
