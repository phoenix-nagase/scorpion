#include "types.h"

extern int gFlightObjects[], gVsPreviewPitch[], gVsPreviewYaw[], gDropMatrix[];
extern int gPlayerFlightX[], gPlayerFlightY[], gPlayerFlightZ[];
extern int gAimTable, gRadarScale;
extern u8 gRadarLabel[], gRadarCenter[], gRadarBlips[], gRadarBox[];
extern u16 gRadarLabelY, gRadarCenterY, gRadarBoxY;
extern u16 gAimOffsetX, gAimOffsetY, gRadarPosition[];
extern int findClosestOpponent(int, int *);
extern void buildViewRotation(s16 *, int *), gsLoadRotation(int *), SetTransMatrix(int *);
extern void RotTrans(s16 *, int *, int *);
extern void GsSortSprite(int, int, int), gsSortBox(int, int, int);

#define BLIP(idx, off) (*(s16 *)(gRadarBlips + (idx) + (off)))
#define UBLIP(idx, off) (*(u16 *)(gRadarBlips + (idx) + (off)))

#define FIELD(name, off) (*(int *)((u8 *)(name) + (off)))

void drawThreatDisplay(int side) {
    register int origin __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int i __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int p __asm__("$18") = side; /* FAKE(asm): preserve register allocation */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int temp __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int a __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int b __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int c __asm__("$6"); /* FAKE(asm): preserve register allocation */
    int matrix[8], pos[4];
    s16 vector[4];
    int radius, flag;

    __asm__("" : "=r"(p) : "0"(p)); /* FAKE(asm): preserve load and argument order */
    a = gFlightObjects[p];
    __asm__ volatile("" : "=r"(p) : "0"(p)); /* FAKE(asm): preserve load and argument order */
    i = !p;
    temp = findClosestOpponent(a, &radius);
    value = temp < 8192;
    if (value) {
        gRadarScale = 0x124924;
        value = 112;
    } else if ((value = temp < 16384)) {
        gRadarScale = 0x249249;
        value = 96;
    } else {
        gRadarScale = 0x492492;
        value = 80;
    }
    gRadarLabel[14] = value;
    if (!p)
        value = gRadarPosition[0] + gAimOffsetX + 60;
    else
        value = gRadarPosition[0] + gAimOffsetX + 164;
    *(s16 *)(gRadarLabel + 4) = value;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    a = (int)&gRadarLabelY;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    origin = (int)gRadarPosition + 4;
    __asm__("" : "=r"(origin) : "0"(origin)); /* FAKE(asm): preserve load and argument order */
    value = *(u16 *)origin;
    temp = gAimOffsetY;
    b = gAimTable;
    c = 1;
    __asm__("" : : "r"(c)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)a = value + temp;
    GsSortSprite(a - 6, b, c);
    if (!p)
        value = gAimOffsetX + *(u16 *)(origin - 4) + 84;
    else
        value = gAimOffsetX + gRadarPosition[0] + 188;
    *(s16 *)(gRadarCenter + 4) = value;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    a = (int)&gRadarCenterY;
    c = 1;
    __asm__("" : "=r"(a), "=r"(c) : "0"(a), "1"(c)); /* FAKE(asm): preserve load and argument order */
    temp = gAimOffsetY;
    value = gRadarPosition[2];
    b = gAimTable;
    temp += 24;
    *(s16 *)a = value + temp;
    GsSortSprite(a - 6, b, c);
    temp = p * 968;
    value = FIELD(gVsPreviewPitch, temp);
    a = 360;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    vector[0] = -(value / a);
    value = FIELD(gVsPreviewYaw, temp) / a;
    b = (int)matrix;
    __asm__("" : : "r"(b)); /* FAKE(asm): preserve load and argument order */
    vector[2] = 0;
    a = (int)vector;
    __asm__("" : : "r"(a)); /* FAKE(asm): preserve load and argument order */
    vector[1] = -value;
    buildViewRotation((s16 *)a, (int *)b);
    gsLoadRotation(matrix);
    SetTransMatrix(gDropMatrix);
    radius = 28;
    do {
        a = gFlightObjects[i];
        if (!*(int *)(a + 48)) continue;
        if (*(int *)(a + 68) <= 0) continue;
        value = 0xb500;
        temp = *(int *)(a + 4);
        if (temp > value) continue;
        temp = *(int *)(a + 36);
        if ((unsigned)(temp - 5) < 2 || temp == 7 || temp == 19) {
            temp = gRadarLabel[14];
            switch (temp) {
            case 80: case 96:
                __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
                if (p)
                    goto second; /* FAKE(goto): retain shared dispatch tails. */
                value = gRadarPosition[0];
                temp = gAimOffsetX;
                value += temp;
                __asm__ volatile("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
                value += 60;
                goto box; /* FAKE(goto): retain shared dispatch tails. */
            case 112:
                break;
            }
        }
        value = (int)gFlightObjects;
        b = (i << 2) + value;
        origin = p * 121;
        value = *(int *)b;
        origin <<= 3;
        temp = FIELD(gPlayerFlightX, origin);
        value = *(int *)(value + 72);
        a = gRadarScale;
        value -= temp;
        vector[0] = value / a;
        value = *(int *)b;
        temp = FIELD(gPlayerFlightZ, origin);
        value = *(int *)(value + 80);
        value -= temp;
        vector[2] = value / a;
        value = *(int *)b;
        temp = FIELD(gPlayerFlightY, origin);
        value = *(int *)(value + 76);
        value -= temp;
        value /= a;
        c = (int)&flag;
        b = (int)pos;
        a = (int)vector;
        __asm__("" : : "r"(a), "r"(b), "r"(c)); /* FAKE(asm): preserve load and argument order */
        vector[1] = value;
        RotTrans((s16 *)a, (int *)b, (int *)c);
        temp = FIELD(gVsPreviewPitch, origin);
        temp -= 0x5a000;
        value = 0xb3fff;
        if ((unsigned)temp <= (unsigned)value) {
            temp = i << 3;
            value = *(u16 *)pos;
            temp += i;
            temp <<= 2;
            BLIP(temp, 4) = -value;
        } else {
            value = i << 3;
            temp = *(u16 *)pos;
            value += i;
            value <<= 2;
            BLIP(value, 4) = temp;
        }
        value = i << 3;
        temp = *(u16 *)(pos + 2);
        value += i;
        value <<= 2;
        temp = -temp;
        BLIP(value, 6) = temp;
        value = BLIP(value, 4);
        a = radius;
        if (value < 0) value = -value;
        if (value >= a) continue;
        value = (s16)temp;
        if (value < 0) value = -value;
        if (value >= a) continue;
        value = i << 2;
        a = FIELD(gFlightObjects, value);
        temp = *(int *)a;
        if (temp == 1) {
            value = i * 36;
            BLIP(value, 16) = 16;
        } else {
            value = i * 36;
            BLIP(value, 16) = 0;
        }
        value = i << 2;
        value = FIELD(gFlightObjects, value);
        if (*(int *)(value + 36) < 32) {
            value = i * 36;
            temp = 128;
        } else {
            value = i * 36;
            temp = 131;
        }
        gRadarBlips[value + 14] = temp;
        if (!p) {
            b = i * 9;
            value = gRadarPosition[0];
            temp = *(u16 *)&radius;
            b <<= 2;
            a = UBLIP(b, 4);
            value += temp;
            temp = gAimOffsetX;
            a += 60;
        } else {
            b = i * 9;
            value = gRadarPosition[0];
            temp = *(u16 *)&radius;
            b <<= 2;
            a = UBLIP(b, 4);
            value += temp;
            temp = gAimOffsetX;
            a += 164;
        }
        value += temp;
        a += value;
        BLIP(b, 4) = a;
        a = i << 3;
        temp = *(u16 *)(gRadarBox + 6);
        value = *(u16 *)&radius;
        a += i;
        a <<= 2;
        temp += value;
        value = UBLIP(a, 6);
        b = gAimTable;
        c = 1;
        __asm__("" : : "r"(c)); /* FAKE(asm): preserve load and argument order */
        BLIP(a, 6) = value + temp;
        value = (int)gRadarBlips;
        GsSortSprite(a + value, b, c);
    } while (0); /* FAKE(block): collect the single opponent rejection paths. */
    if (!p)
        value = gRadarPosition[0] + gAimOffsetX + 60;
    else {
second:
        value = gRadarPosition[0] + gAimOffsetX + 164;
    }
box:
    *(s16 *)(gRadarBox + 4) = value;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    a = (int)&gRadarBoxY;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value = gRadarPosition[2];
    temp = gAimOffsetY;
    b = gAimTable;
    c = 1;
    __asm__("" : : "r"(c)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)a = value + temp;
    gsSortBox(a - 6, b, c);
}
