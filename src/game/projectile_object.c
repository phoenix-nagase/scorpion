#include "types.h"

extern int gDifficulty, gAttachmentSlots[], gObjects[], gInputDepths[];
extern s16 gAttachmentHealth[], gCarrierHealth[];
extern u8 gAttachmentModels[];
extern int findFreeObject(void), biosRand(void);
extern void updateFlightAngles(int *, int *), computeVelocity(int *);
extern void createTrail(int *, int), queuePositionedSound(int *, int);
extern void createVerticalGlow(int, int, int), updateReinforcement(int *), updateAttachments(int *);

#define F(off) p[(off) / 4]
#define FIELD(base, idx, off) (*(int *)((int)(base) + (idx) + (off)))
#define OBJECT_STRIDE(n) do { \
    value = ((n) << 1) + (n); \
    value = (value << 2) + (n); \
    value = (value << 3) - (n); \
} while (0)

void updateProjectileObject(int *object) {
    static void *const states[] = {&&init, &&fly, &&spin, &&turn, &&fall};
    /* FAKE(asm): preserve the original register allocation */
    register int *p __asm__("$16") = object;
    register int i __asm__("$17");
    register int one __asm__("$18");
    register int list __asm__("$19");
    register int slots __asm__("$20");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    int pos[4];

    temp = F(268);
    value = 4;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    if ((unsigned)value < (unsigned)temp) goto done; /* FAKE(goto): preserve the shared control path */
    value = temp << 2;
    goto **(void **)((char *)states + value); /* FAKE(goto): reproduce the indexed state dispatch */
init:
    F(252) = 640;
    value = F(268);
    temp = gDifficulty;
    F(312) = 0;
    F(268) = value + 1;
    F(332) = 4;
    if (temp != 2) {
        value = 0x30000;
    } else {
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        value = 0x2c000;
    }
    F(88) = value;
    i = 0;
    slots = (int)gAttachmentSlots;
    one = 1;
    list = (int)gAttachmentHealth;
    do {
        a = findFreeObject();
        value = i << 2;
        value += slots;
        *(int *)value = a;
        temp = (a << 1) + a;
        temp = (temp << 2) + a;
        temp = (temp << 3) - a;
        temp <<= 2;
        FIELD(gObjects, temp, 48) = 21;
        value = gDifficulty;
        FIELD(gObjects, temp, 52) = one;
        value <<= 1;
        value += list;
        value = *(s16 *)value;
        ++i;
        FIELD(gObjects, temp, 0) = one;
        FIELD(gObjects, temp, 68) = value;
    } while (i < 4);
    i = 4;
    list = (int)gAttachmentSlots;
    one = 1;
    do {
        a = findFreeObject();
        value = i << 2;
        value += list;
        *(int *)value = a;
        OBJECT_STRIDE(a);
        temp = value << 2;
        FIELD(gObjects, temp, 48) = 22;
        FIELD(gObjects, temp, 52) = one;
        FIELD(gObjects, temp, 68) = 60;
        FIELD(gObjects, temp, 12) = F(8);
        FIELD(gObjects, temp, 24) = (i - 4) & 3;
        value = (int)gObjects;
        value = temp + value;
        FIELD(value, 0, 64) = 0;
        FIELD(value, 0, 40) = 0;
        FIELD(gObjects, temp, 276) = 0;
        FIELD(gObjects, temp, 36) = 47;
        FIELD(gObjects, temp, 0) = one;
        if (i < 6) {
            FIELD(gObjects, temp, 268) = one;
        } else {
            OBJECT_STRIDE(a);
            value <<= 2;
            temp = 2;
            FIELD(gObjects, value, 268) = temp;
        }
    } while (++i < 10);
    i = 10;
    list = (int)gAttachmentSlots;
    one = 1;
    for (;;) {
        a = findFreeObject();
        value = i << 2;
        value += list;
        *(int *)value = a;
        OBJECT_STRIDE(a);
        value <<= 2;
        temp = 22;
        FIELD(gObjects, value, 48) = temp;
        FIELD(gObjects, value, 52) = one;
        temp = 3;
        FIELD(gObjects, value, 268) = temp;
        FIELD(gObjects, value, 40) = one;
        temp = gAttachmentModels[i - 10];
        FIELD(gObjects, value, 0) = one;
        i++;
        FIELD(gObjects, value, 36) = temp;
        if (i >= 15) goto done; /* FAKE(goto): preserve the shared control path */
        __asm__(""); /* FAKE(asm): preserve load and argument order */
    }
fly:
    F(112) = 0;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    F(112) = 256;
    value = gDifficulty;
    F(116) = 0;
    F(108) = 0;
    if (value) {
        i = (++F(312) & 1024) ? -0x1000000 : -0x2000000;
        temp = F(92);
        if (temp <= 0xb3fff) a = temp;
        else {
            value = -0x168000;
            a = temp + value;
        }
        value = F(76);
        value -= i;
        if (value < 0) value = -value;
        if (value < 256) {
            value = a;
            if (a < 0) value = -value;
            if (value < 512) a = 0;
            else if (a > 0) a -= 512;
            else a += 512;
        } else if (F(76) < i) {
            a -= 512;
            if (a < -24576) a = -24576;
        } else {
            a += 512;
            if (a > 24576) a = 24576;
        }
        if (a > 0) F(92) = a;
        else {
            value = 0x168000;
            value = a + value;
            F(92) = value;
        }
    }
    updateFlightAngles(p + 23, p + 27);
    F(140) = F(92);
    F(144) = F(96);
    value = F(100);
    a = (int)(p + 18);
    __asm__("" : : "r"(a)); /* FAKE(asm): preserve load and argument order */
    F(148) = value;
    computeVelocity((int *)a);
    F(72) += F(124);
    F(76) += F(128);
    value = F(80);
    temp = F(132);
    a = 0;
    i = 0;
    F(80) = value + temp;
    temp = (int)gAttachmentSlots;
    do {
        value = i << 2;
        value += temp;
        value = *(int *)value;
        i++;
        if (value < 0) a++;
    } while (i < 4);
    value = a < 4;
    if (value) goto done; /* FAKE(goto): preserve the shared control path */
    F(268)++;
    value = gCarrierHealth[gDifficulty];
    F(356) = 0;
    F(68) = value;
    F(360) = 16;
    goto done; /* FAKE(goto): preserve the shared control path */
spin:
    value = F(356);
    F(116) = 0;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    F(116) = value;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    value = F(356);
    F(112) = 0;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    if (value < 0) value = -value;
    __asm__("" : : "r"(value) : "memory"); /* FAKE(asm): reload object fields */
    F(108) = 0;
    if (value > 1280) F(268)++;
    value = F(356);
    temp = F(360);
    value += temp;
    temp = F(92);
    F(356) = value;
    if (temp <= 0xb3fff) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        a = temp;
    } else {
        value = -0x170000;
        __asm__("" : "=r"(value) : "0"(value) : "memory"); /* FAKE(asm): reload object fields */
        temp = F(92);
        value |= 0x8000;
        a = temp + value;
    }
    value = a;
    if (a < 0) value = -value;
    if (value < 512) a = 0;
    else if (a > 0) a -= 512;
    else a += 512;
    if (a > 0) F(92) = a;
    else {
        value = 0x168000;
        value = a + value;
        F(92) = value;
    }
    temp = gDifficulty;
    a = (int)(p + 23);
    if (temp != 2) goto advance; /* FAKE(goto): preserve the shared control path */
    temp = F(88);
    if (temp > 0x28000) {
        value = temp - 4096;
        F(88) = value;
    }
    goto advance; /* FAKE(goto): preserve the shared control path */
turn:
    temp = F(100);
    F(116) = 0;
    F(112) = 0;
    F(108) = 0;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    F(112) = -256;
    F(360) = temp > 0xb3fff ? 16 : -16;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    temp = F(356);
    value = F(360);
    a = F(100);
    temp += value;
    F(356) = temp;
    if (a <= 0xb3fff) {
        if (a <= 0x1b6bf) F(116) = temp;
    } else {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = F(100);
        if (temp > 0x14c940) F(116) = F(356);
    }
    updateFlightAngles(p + 23, p + 27);
    F(140) = F(92);
    F(144) = F(96);
    value = F(100);
    a = (int)(p + 18);
    __asm__("" : : "r"(a)); /* FAKE(asm): preserve load and argument order */
    F(148) = value;
    computeVelocity((int *)a);
    F(72) += F(124);
    F(76) += F(128);
    value = F(80);
    temp = F(132);
    value += temp;
    temp = F(28);
    F(80) = value;
    if (temp == 2) F(92) = 4096;
    else F(92) = 0;
    if (F(68) <= 0) {
        value = F(268);
        F(312) = 0;
        F(268) = value + 1;
    }
    goto done; /* FAKE(goto): preserve the shared control path */
fall:
    if (++F(312) > 90) F(60) = 0;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    if (F(312) & 1) {
        temp = biosRand();
        if (temp < 0) temp += 15;
        value = temp >> 4;
        temp = value;
        if (value < 0) value += 2047;
        value >>= 11;
        value <<= 11;
        value = temp - value;
        temp = F(72);
        value -= 1024;
        value <<= 12;
        pos[0] = value + temp;
        temp = biosRand();
        if (temp < 0) temp += 31;
        value = temp >> 5;
        temp = value;
        if (value < 0) value += 1023;
        value >>= 10;
        value <<= 10;
        value = temp - value;
        temp = value << 12;
        value = F(76);
        pos[1] = value - temp;
        temp = biosRand();
        if (temp < 0) temp += 15;
        value = temp >> 4;
        temp = value;
        if (value < 0) value += 2047;
        value >>= 11;
        value <<= 11;
        value = temp - value;
        value -= 1024;
        value <<= 12;
        temp = F(80);
        a = (int)pos;
        b = 32768;
        __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
        pos[2] = value + temp;
        createTrail((int *)a, b);
        if (F(312) & 1) {
            b = -524288;
            value = F(76);
            a = F(72);
            c = F(80);
            createVerticalGlow(a, value + b, c);
        }
    }
    value = biosRand();
    temp = 655;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value /= temp;
    temp = 50;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    temp = value % temp;
    temp = temp < 3;
    if (temp) queuePositionedSound(p + 18, 19);
    value = F(356);
    F(116) = 0;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    F(116) = value;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    value = F(356);
    F(112) = 0;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    if (value < 0) value = -value;
    __asm__("" : : "r"(value) : "memory"); /* FAKE(asm): reload object fields */
    F(108) = 0;
    if (value < 128) F(356) = 0;
    else {
        value = F(356);
        if (value > 0) value -= 128;
        else {
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = F(356);
            value += 128;
        }
        F(356) = value;
    }
    F(356) += F(360);
    value = F(92);
    value -= 16;
    F(92) = value;
    if (value < -512) F(92) = -512;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    a = (int)(p + 23);
advance:
    updateFlightAngles((int *)a, p + 27);
    F(140) = F(92);
    F(144) = F(96);
    value = F(100);
    a = (int)(p + 18);
    __asm__("" : : "r"(a)); /* FAKE(asm): preserve load and argument order */
    F(148) = value;
    computeVelocity((int *)a);
    F(72) += F(124);
    F(76) += F(128);
    F(80) += F(132);
done:
    updateReinforcement(p);
    value = F(8);
    temp = (value << 1) + value;
    temp <<= 2;
    value = FIELD(gInputDepths, temp, 0);
    if (value < 3584) F(252) = 640;
    else F(252) = 0;
    updateAttachments(p);
    F(28) = 0;
}
