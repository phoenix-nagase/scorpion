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
extern void createGlow(int, int, int), updateFlightAngles(int *, int *);
extern int biosRand(void);

int crashWideAircraft(Wreck *source) {
    /* FAKE(asm): preserve the original register allocation */
    register s16 *vec __asm__("$16");
    register Wreck *p __asm__("$17") = source;
    register int result __asm__("$18");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    int pos[4];
    s16 angles[4], offset[4];
    int flags[7];

    value = p->pitch;
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    angles[0] = value / temp;
    angles[1] = p->yaw / temp;
    value = p->roll / temp;
    b = (int)gVelocityMatrix;
    a = (int)angles;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    angles[2] = value;
    buildObjectRotation((s16 *)a, (int *)b);
    a = (int)gVelocityMatrix;
    result = 0;
    gsLoadRotation((int *)a);
    SetTransMatrix(gDropMatrix);
    temp = p->state;
    switch (temp) {
    case 0:
        p->health = -1;
        p->timer = 180;
        pos[0] = p->x;
        pos[1] = p->y;
        value = p->z;
        a = (int)pos;
        b = 12288;
        __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
        pos[2] = value;
        createTrail((int *)a, b);
        queuePositionedSound(&p->x, 5);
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
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            temp = *(int *)((int)gPilotRollRates + temp);
            value = (unsigned)value >> 31;
        } else {
            temp = p->model;
            value = (temp << 3) + temp;
            value <<= 2;
            value = *(int *)((int)gPilotRollRates + value);
            value = -value;
            temp = (unsigned)value >> 31;
        }
        value += temp;
        p->dRoll = value >> 1;
        p->dPitch = -512;
        value = p->state;
        p->dYaw = 0;
        p->state = value + 1;
        break;
    case 1:
        temp = p->timer;
        if (temp >= 21) {
            value = 18;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            temp %= value;
            switch (temp) {
            case 0:
                a = (int)pos;
                __asm__("" : : "r"(a)); /* FAKE(asm): preserve load and argument order */
                pos[0] = p->x;
                pos[1] = p->y;
                value = p->z;
                b = 4096;
                __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
                pos[2] = value;
                createTrail((int *)a, b);
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                goto sound; /* FAKE(goto): preserve the shared control path */
            case 6:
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
                offset[2] = 0;
                offset[1] = -15;
                offset[0] = 10;
                RotTrans(vec, pos, flags);
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                goto trail; /* FAKE(goto): preserve the shared control path */
            case 12:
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
                offset[0] = -10;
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
                createTrail((int *)a, 4096);
sound:
                stopSoundCue(5);
                queuePositionedSound(&p->x, 5);
            }
        }
        if (!(p->timer & 3)) {
            createGlow(p->x, p->y, p->z);
            if (p->timer < 150) {
                angles[0] = 25;
                angles[1] = 20;
                angles[2] = 60;
                RotTrans(angles, pos, flags + 2);
                a = pos[0];
                b = pos[1];
                c = pos[2];
                a <<= 12;
                pos[0] = a;
                b <<= 12;
                pos[1] = b;
                c <<= 12;
                pos[2] = c;
                value = p->x;
                a += value;
                pos[0] = a;
                value = p->y;
                b += value;
                pos[1] = b;
                value = p->z;
                c += value;
                pos[2] = c;
                createGlow(a, b, c);
            }
            if (p->timer < 130) {
                angles[0] = -20;
                angles[1] = -10;
                angles[2] = 30;
                RotTrans(angles, pos, flags + 2);
                a = pos[0];
                b = pos[1];
                c = pos[2];
                a <<= 12;
                pos[0] = a;
                b <<= 12;
                pos[1] = b;
                c <<= 12;
                pos[2] = c;
                value = p->x;
                a += value;
                pos[0] = a;
                value = p->y;
                b += value;
                pos[1] = b;
                value = p->z;
                c += value;
                pos[2] = c;
                createGlow(a, b, c);
            }
            if (p->timer < 60) {
                if (p->model == 21) {
                    angles[0] = 200;
                    value = 40;
                } else {
                    angles[0] = 170;
                    value = 20;
                }
                angles[1] = value;
                angles[2] = 0;
                RotTrans(angles, pos, flags + 2);
                a = pos[0];
                b = pos[1];
                c = pos[2];
                a <<= 12;
                pos[0] = a;
                b <<= 12;
                pos[1] = b;
                c <<= 12;
                pos[2] = c;
                value = p->x;
                a += value;
                pos[0] = a;
                value = p->y;
                b += value;
                pos[1] = b;
                value = p->z;
                c += value;
                pos[2] = c;
                createGlow(a, b, c);
            }
            if (p->timer < 30) {
                if (p->model == 21) {
                    angles[0] = -130;
                    value = 40;
                } else {
                    angles[0] = -150;
                    value = 20;
                }
                angles[1] = value;
                angles[2] = 0;
                RotTrans(angles, pos, flags + 2);
                a = pos[0];
                b = pos[1];
                c = pos[2];
                a <<= 12;
                pos[0] = a;
                b <<= 12;
                pos[1] = b;
                c <<= 12;
                pos[2] = c;
                value = p->x;
                a += value;
                pos[0] = a;
                value = p->y;
                b += value;
                pos[1] = b;
                value = p->z;
                c += value;
                pos[2] = c;
                createGlow(a, b, c);
            }
        }
        temp = p->timer;
        a = (int)offset;
        if (temp == 150 || !temp) {
            offset[0] = 25;
            offset[1] = 20;
            offset[2] = 60;
            RotTrans((s16 *)a, pos, flags + 3);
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
            stopSoundCue(5);
            queuePositionedSound(&p->x, 5);
        }
        temp = p->timer;
        a = (int)offset;
        if (temp == 130 || !temp) {
            offset[0] = -20;
            offset[1] = -10;
            offset[2] = 30;
            RotTrans((s16 *)a, pos, flags + 4);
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
            stopSoundCue(5);
            queuePositionedSound(&p->x, 5);
        }
        temp = p->timer;
        if (temp == 60) {
            if (p->model == 21) {
                offset[0] = 200;
                value = 40;
            } else {
                offset[0] = 170;
                value = 20;
            }
            offset[1] = value;
            offset[2] = 0;
            RotTrans(offset, pos, flags + 5);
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
            stopSoundCue(5);
            queuePositionedSound(&p->x, 5);
        }
        temp = p->timer;
        if (temp == 30) {
            if (p->model == 21) {
                offset[0] = -130;
                value = 40;
            } else {
                offset[0] = -150;
                value = 20;
            }
            offset[1] = value;
            offset[2] = 0;
            RotTrans(offset, pos, flags + 6);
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
            stopSoundCue(5);
            queuePositionedSound(&p->x, 5);
        }
        if (p->timer < 171) p->spin += 336;
        updateFlightAngles(&p->pitch, &p->dPitch);
        result |= 8;
        if (p->timer == 10) {
            pos[0] = p->x;
            pos[1] = p->y;
            value = p->z;
            a = (int)pos;
            b = 24576;
            __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
            pos[2] = value;
            createTrail((int *)a, b);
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
        b = 28672;
        __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
        pos[2] = value;
        createTrail((int *)a, b);
        queuePositionedSound(&p->x, 5);
        return 0;
    }
    return result | 1;
}
