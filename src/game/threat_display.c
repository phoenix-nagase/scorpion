#include "types.h"

extern int gFlightObjects[], gRangeOrigin[], gPlayerRotation[], gDropMatrix[];
extern int gTrailFrame, gAimTable, gFlightButtons, gCompassButton, gRadarScale, gDifficulty;
extern int gHudAttackState, gAttackTimer, gHudAttackTime;
extern u8 gRadarLabel[], gRadarCenter[], gRadarBlips[], gRadarBox[];
extern short gAimOffsetX, gAimOffsetY, gRadarPosition[];
extern int findClosestOpponent(int, int *);
extern void buildViewRotation(s16 *, int *), gsLoadRotation(int *), SetTransMatrix(int *);
extern void RotTrans(s16 *, int *, int *), updateFlightSound(int);
extern void GsSortSprite(int, int, int), gsSortBox(int, int, int);

#define BLIP(idx, off) (*(s16 *)(gRadarBlips + (idx) + (off)))
#define UBLIP(idx, off) (*(u16 *)(gRadarBlips + (idx) + (off)))

void drawThreatDisplay(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int i __asm__("$16");
    register int list __asm__("$17");
    register int origin __asm__("$18");
    register int aircraft __asm__("$19");
    register int enemies __asm__("$20") = 0;
    register int marked __asm__("$21");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    int matrix[8], pos[4];
    s16 vector[4];
    int radius, flag;

    value = gTrailFrame;
    aircraft = 0;
    value &= 1;
    marked = 0;
    if (!value) {
        i = findClosestOpponent(gFlightObjects[0], &radius);
        if (i < 8192) {
            gRadarScale = 0x124924;
            value = 112;
        } else if (i < 16384) {
            gRadarScale = 0x249249;
            value = 96;
        } else {
            gRadarScale = 0x492492;
            value = 80;
        }
        gRadarLabel[14] = value;
        __asm__("" : : "r"(i)); /* FAKE(asm): preserve load and argument order */
    }
    a = (int)gRadarLabel + 4;
    i = (int)gRadarPosition;
    origin = (int)&gAimOffsetX;
    __asm__("" : "=r"(a), "=r"(i), "=r"(origin) : "0"(a), "1"(i), "2"(origin)); /* FAKE(asm): preserve load and argument order */
    temp = *(u16 *)origin;
    value = *(u16 *)i;
    list = (int)&gAimOffsetY;
    __asm__("" : "=r"(list) : "0"(list)); /* FAKE(asm): preserve load and argument order */
    temp += 2;
    *(s16 *)a = value + temp;
    value = *(u16 *)(i + 4);
    temp = *(u16 *)list;
    b = gAimTable;
    c = 1;
    __asm__("" : : "r"(c)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)(a + 2) = value + temp;
    GsSortSprite(a - 4, b, c);
    value = gFlightButtons;
    temp = gCompassButton;
    if (value & temp) return;
    c = 1;
    a = (int)gRadarCenter + 4;
    __asm__("" : "=r"(a), "=r"(c) : "0"(a), "1"(c)); /* FAKE(asm): preserve load and argument order */
    temp = *(u16 *)origin;
    value = *(u16 *)i;
    temp += 24;
    *(s16 *)a = value + temp;
    temp = *(u16 *)list;
    value = *(u16 *)(i + 4);
    b = gAimTable;
    temp += 24;
    *(s16 *)(a + 2) = value + temp;
    GsSortSprite(a - 4, b, c);
    a = (int)gPlayerRotation;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value = *(int *)a;
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    vector[0] = -(value / temp);
    value = *(int *)(a + 4) / temp;
    b = (int)matrix;
    __asm__("" : : "r"(b)); /* FAKE(asm): preserve load and argument order */
    vector[2] = 0;
    a = (int)vector;
    __asm__("" : : "r"(a)); /* FAKE(asm): preserve load and argument order */
    vector[1] = -value;
    buildViewRotation((s16 *)a, (int *)b);
    gsLoadRotation(matrix);
    a = (int)gDropMatrix;
    i = 1;
    SetTransMatrix((int *)a);
    radius = 28;
    list = (int)gFlightObjects;
    origin = (int)gRangeOrigin;
    __asm__("" : "=r"(list), "=r"(origin) : "0"(list), "1"(origin)); /* FAKE(asm): preserve load and argument order */
    do {
        value = i << 2;
        value += list;
        a = *(int *)value;
        if (!*(int *)(a + 48)) continue;
        if (*(int *)(a + 68) <= 0) continue;
        value = 0xb500;
        temp = *(int *)(a + 4);
        if (temp > value) continue;
        temp = *(int *)(a + 36);
        if ((unsigned)(temp - 5) < 2 || temp == 7 || temp == 19) {
            value = i << 2;
            value += list;
            value = *(int *)value;
            temp = *(int *)value;
            if (temp == 1) {
                temp = gRadarLabel[14];
                switch (temp) {
                case 96:
                    if (gDifficulty >= 2) continue;
                    break;
                case 80:
                    if (gDifficulty > 0) continue;
                    break;
                case 112: break;
                }
            }
        }
        b = i << 2;
        b += list;
        value = *(int *)b;
        temp = *(int *)origin;
        value = *(int *)(value + 72);
        a = gRadarScale;
        value -= temp;
        vector[0] = value / a;
        value = *(int *)b;
        temp = *(int *)(origin + 8);
        value = *(int *)(value + 80);
        value -= temp;
        vector[2] = value / a;
        value = *(int *)b;
        temp = *(int *)(origin + 4);
        value = *(int *)(value + 76);
        value -= temp;
        value /= a;
        c = (int)&flag;
        b = (int)pos;
        a = (int)vector;
        __asm__("" : : "r"(a), "r"(b), "r"(c)); /* FAKE(asm): preserve load and argument order */
        vector[1] = value;
        RotTrans((s16 *)a, (int *)b, (int *)c);
        temp = gPlayerRotation[0];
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
        temp = i << 3;
        value = *(u16 *)(pos + 2);
        temp += i;
        temp <<= 2;
        a = -value;
        value = BLIP(temp, 4);
        BLIP(temp, 6) = a;
        temp = radius;
        if (value < 0) value = -value;
        if (value >= temp) continue;
        value = (s16)a;
        if (value < 0) value = -value;
        if (value >= temp) continue;
        value = i << 2;
        value += list;
        a = *(int *)value;
        temp = *(int *)a;
        if (temp == 1) {
            value = *(int *)(a + 36);
            enemies++;
            if (value < 32) aircraft++;
            value = (i << 3) + i;
            value <<= 2;
            BLIP(value, 16) = 16;
        } else {
            value = (i << 3) + i;
            value <<= 2;
            BLIP(value, 16) = 0;
        }
        value = i << 2;
        value += list;
        value = *(int *)value;
        if (*(int *)(value + 60) > 0) marked++;
        value = i << 2;
        value += list;
        value = *(int *)value;
        if (*(int *)(value + 36) < 32) {
            value = ((i << 3) + i) << 2;
            temp = 128;
        } else {
            value = ((i << 3) + i) << 2;
            temp = 131;
        }
        gRadarBlips[value + 14] = temp;
        b = ((i << 3) + i) << 2;
        c = (int)gRadarBox + 4;
        __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
        temp = *(u16 *)c;
        a = *(u16 *)&radius;
        value = UBLIP(b, 4);
        temp += a;
        BLIP(b, 4) = value + temp;
        temp = *(u16 *)(c + 2);
        value = UBLIP(b, 6);
        temp += a;
        BLIP(b, 6) = value + temp;
        a = (int)gRadarBlips;
        a = b + a;
        GsSortSprite(a, gAimTable, 1);
    } while (++i < 64);

    value = 15;
    if (aircraft) {

        temp = gHudAttackState;
        if (temp == value) updateFlightSound(11);
        gHudAttackState++;
    } else gHudAttackState = 0;
    value = 90;
    if (enemies) {
        gAttackTimer = 0;
    } else {
        temp = gAttackTimer;
        if (temp == value) updateFlightSound(30);
        gAttackTimer++;
    }
    value = 300;
    if (marked) {
        gHudAttackTime = 0;
    } else {
        temp = gHudAttackTime;
        if (temp == value) updateFlightSound(31);
        gHudAttackTime++;
    }
    b = (int)gRadarPosition;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    value = *(u16 *)b;
    temp = (u16)gAimOffsetX;
    a = (int)gRadarBox + 4;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)a = value + temp;
    value = *(u16 *)(b + 4);
    temp = (u16)gAimOffsetY;
    b = gAimTable;
    c = 1;
    __asm__("" : : "r"(c)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)(a + 2) = value + temp;
    gsSortBox(a - 4, b, c);
}
