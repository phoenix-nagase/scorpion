#include "types.h"

extern int gDifficulty, gPilotFireDelays[], *gFlightObjects[];
extern int hasOpponentInRange(int *), findNearbyOpponent(int *, int *);
extern void launchProjectile(int *), getAimAngles(int, int, int);
extern int gVelocityMatrix[], gDropMatrix[];
extern void buildObjectRotation(s16 *, int *), gsLoadRotation(int *), SetTransMatrix(int *);
extern void RotTrans(s16 *, int *, int *), launchAt(int, int, int);

#define FIELD(off) p[(off) / 4]
#define READ(addr, off) (*(int *)((addr) + (off)))

void firePilotWeapons(int *object) {
    /* FAKE(asm): preserve the original register allocation */
    register s16 *vec __asm__("$16");
    register int *origin __asm__("$17");
    register int *p __asm__("$18") = object;
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    int index[2], pos[4], rotation[4];
    s16 offset[4];
    int aim[2], target[50], flags[2];

    temp = FIELD(36);
    if (temp < 17 || temp == 22) {
        if (!hasOpponentInRange(p)) return;
        if (!FIELD(0x14c)) launchProjectile(p);
        if (--FIELD(0x14c) < 0) FIELD(0x14c) = 6;
    } else if (temp == 17) {
        temp = FIELD(0x14c);
        if (temp >= 15) goto tick; /* FAKE(goto): preserve the shared control path */
        value = temp;
        if (value < 0) value += 3;
        value >>= 2;
        value <<= 2;
        if (temp == value && findNearbyOpponent(p, index)) {
            b = (int)target;
            a = index[0];
            value = (int)gFlightObjects;
            a <<= 2;
            a += value;
            temp = READ(a, 0);
            value = READ(temp, 124);
            temp = READ(temp, 72);
            target[0] = (value << 2) + temp;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            temp = READ(a, 0);
            value = READ(temp, 128);
            temp = READ(temp, 76);
            target[1] = (value << 2) + temp;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            temp = READ(a, 0);
            value = READ(temp, 132);
            c = (int)aim;
            temp = READ(temp, 80);
            a = (int)(p + 18);
            __asm__("" : : "r"(a), "r"(b), "r"(c)); /* FAKE(asm): preserve load and argument order */
            target[2] = (value << 2) + temp;
            getAimAngles(a, b, c);

            value = FIELD(92);
            temp = 360;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            offset[0] = value / temp;
            offset[1] = FIELD(96) / temp;
            value = FIELD(100) / temp;
            vec = offset;
            b = (int)gVelocityMatrix;
            a = (int)vec;
            __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
            offset[2] = value;
            buildObjectRotation((s16 *)a, (int *)b);
            gsLoadRotation(gVelocityMatrix);
            SetTransMatrix(gDropMatrix);
            offset[1] = 0;
            offset[0] = 0;
            offset[2] = -400;
            origin = pos;
            RotTrans(vec, origin, flags);
            temp = pos[0];
            a = pos[1];
            b = pos[2];
            temp <<= 12;
            pos[0] = temp;
            a <<= 12;
            pos[1] = a;
            b <<= 12;
            pos[2] = b;
            value = FIELD(72);
            temp += value;
            pos[0] = temp;
            value = FIELD(76);
            a += value;
            pos[1] = a;
            value = FIELD(80);
            b += value;
            value = aim[0];
            pos[2] = b;
            temp = (value << 1) + value;
            value = (temp << 4) - temp;
            temp = FIELD(92);
            value <<= 3;
            rotation[0] = value + temp;
            value = aim[1];
            c = (int)rotation;
            a = (int)p;
            temp = (value << 1) + value;
            value = (temp << 4) - temp;
            temp = FIELD(96);
            b = (int)origin;
            value <<= 3;
            rotation[2] = 0;
            value += temp;
            __asm__("" : : "r"(a), "r"(b), "r"(c)); /* FAKE(asm): preserve load and argument order */
            rotation[1] = value;
            launchAt(a, b, c);
        }
tick:
        if (--FIELD(0x14c) < 0) FIELD(0x14c) = gPilotFireDelays[gDifficulty];
    }
}
