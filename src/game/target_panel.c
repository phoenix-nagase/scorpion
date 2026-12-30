#include "types.h"

extern int gFlightButtons, gCompassButton, gGlyphOrderTable, gHudNumberDepth, gMissionIndex;
extern int firstFlightObject __asm__("gFlightObjects"); /* FAKE(asm): address the first slot independently */
extern int gFlightRule, gFlightObjects[], gTrailFrame;
extern s16 gCompassPos[], gAimOffsetX, gAimOffsetY;
extern u8 gCompassLabel[], gCompassDigits[], gCompassNeedle[];
extern u8 gCompassMarkers[], gCompassCenter[], gCompassFace[];
extern void GsSortSprite(int, int, int), gsSortRotatedSprite(int, int, int);
extern void drawHudNumber(int, int, int, int, int);
extern int opponentDistance(int, int);
extern void getAimAngles(int *, int, int *);

#define MARK(type, idx, off) (*(type *)(gCompassMarkers + (idx) + (off)))

void drawTargetPanel(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int i __asm__("$16");
    register int y __asm__("$17");
    register int x __asm__("$18");
    register int list __asm__("$19");
    register int count __asm__("$20") = 1;
    register int visible __asm__("$21") = 0;
    register int best __asm__("$22");
    register int nearest __asm__("$23");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int d __asm__("$7");
    int angles[2], point[50];

    value = gFlightButtons;
    temp = gCompassButton;
    nearest = -1;
    best = 0x100000;
    __asm__("" : "=r"(best) : "0"(best)); /* FAKE(asm): preserve load and argument order */
    value &= temp;
    best |= 1;
    if (!value) return;
    i = (int)gCompassLabel + 4;
    y = (int)gCompassPos;
    list = (int)&gAimOffsetX;
    __asm__("" : "=r"(i), "=r"(y), "=r"(list) : "0"(i), "1"(y), "2"(list)); /* FAKE(asm): preserve load and argument order */
    value = *(u16 *)y;
    temp = *(u16 *)list;
    x = (int)&gAimOffsetY;
    a = i - 4;
    __asm__("" : "=r"(x) : "0"(x), "r"(a)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)i = value + temp + 2;
    value = *(u16 *)(y + 4);
    temp = *(u16 *)x;
    c = 0;
    b = gGlyphOrderTable;
    __asm__("" : : "r"(c), "r"(b)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)(i + 2) = value + temp + 2;
    GsSortSprite(a, b, c);
    gHudNumberDepth = 0;
    a = (int)gCompassDigits;
    c = *(s16 *)i;
    value = gMissionIndex;
    d = *(s16 *)(i + 2);
    b = 0;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    drawHudNumber(a, b, c + 36, d, value + 1);
    gHudNumberDepth = count;
    value = *(u16 *)y;
    temp = *(u16 *)list;
    a = (int)gCompassNeedle + 4;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)a = value + temp + 2;
    value = *(u16 *)(y + 4);
    temp = *(u16 *)x;
    c = 0;
    b = gGlyphOrderTable;
    __asm__("" : : "r"(c), "r"(b)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)(a + 2) = value + temp + 110;
    GsSortSprite(a - 4, b, c);

    if (!gFlightRule) {
        value = gFlightObjects[0];
        x = *(int *)(value + 72);
        if (x < 0) {
            __asm__(""); /* FAKE(asm): preserve load and argument order */
            x += 0xffffff;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = firstFlightObject;
        }
        value = *(int *)(value + 80);
        x >>= 24;
        y = -value;
        x += 64;
        if (y < 0) y += 0xffffff;
        y >>= 24;
        y += 64;
    } else {
        value = gFlightObjects[0];
        x = *(int *)(value + 72);
        if (x < 0) {
            __asm__(""); /* FAKE(asm): preserve load and argument order */
            x += 0x3fffff;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = firstFlightObject;
        }
        value = *(int *)(value + 80);
        x >>= 22;
        y = -value;
        x += 69;
        if (y < 0) y += 0x3fffff;
        y >>= 22;
        y += 190;
    }
    if (x < 0) {
        d = x + 64;
        x = 0;
        if (d < 16) d = 16;
    } else if (x > 128) {
        d = x - 64;
        x = 128;
        if (d > 112) d = 112;
    } else d = 64;
    if (y < 0) {
        c = y + 64;
        y = 0;
        if (c < 16) c = 16;
    } else if (y > 128) {
        c = y - 64;
        y = 128;
        if (c > 112) c = 112;
    } else c = 64;

    temp = gFlightObjects[0];
    value = *(int *)(temp + 96);
    a = (int)gCompassMarkers + 32;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    *(int *)a = value;
    value = *(int *)(temp + 92);
    value -= 0x5a000;
    temp = 0xb4000;
    i = 1;
    if ((unsigned)value <= (unsigned)temp) {
        value = MARK(int, 0, 32);
        *(int *)a = value + temp;
    }
    b = (int)gCompassPos;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    value = *(u16 *)b;
    temp = (u16)gAimOffsetX;
    a = (int)gCompassMarkers + 4;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value += temp;
    value += d;
    *(s16 *)a = value;
    value = *(u16 *)(b + 4);
    temp = (u16)gAimOffsetY;
    b = gGlyphOrderTable;
    value += temp;
    value += c;
    *(s16 *)(a + 2) = value;
    gsSortRotatedSprite(a - 4, b, 0);
    list = (int)gFlightObjects;
    __asm__("" : "=r"(list) : "0"(list)); /* FAKE(asm): preserve load and argument order */
    do {
        value = i << 2;
        value += list;
        temp = *(int *)value;
        if (!*(int *)(temp + 48)) continue;
        if (*(int *)(temp + 68) <= 0) continue;
        if (*(int *)(temp + 60) <= 0 || *(int *)(temp + 56) <= 0) {
            value = i << 2;
            value += list;
            temp = *(int *)value;
            if (*(int *)temp || *(int *)(temp + 36) >= 32) continue;
        }
        if (!gFlightRule) {
            value = (count << 3) + count;
            a = value << 2;
            value = i << 2;
            value += list;
            value = *(int *)value;
            temp = *(int *)(value + 72);
            if (temp < 0) temp += 16777215;
            temp >>= 24;
            value = temp + 128;
            value -= x;
            MARK(s16, a, 4) = value;
            value = (count << 3) + count;
            a = value << 2;
            value = i << 2;
            value += list;
            value = *(int *)value;
            value = *(int *)(value + 80);
            temp = -value;
            if (temp < 0) temp += 16777215;
            temp >>= 24;
            value = temp + 128;
            value -= y;
        } else {
            value = (count << 3) + count;
            a = value << 2;
            value = i << 2;
            value += list;
            value = *(int *)value;
            temp = *(int *)(value + 72);
            if (temp < 0) temp += 4194303;
            temp >>= 22;
            value = temp - x;
            value += 133;
            MARK(s16, a, 4) = value;
            value = (count << 3) + count;
            a = value << 2;
            value = i << 2;
            value += list;
            value = *(int *)value;
            value = *(int *)(value + 80);
            temp = -value;
            if (temp < 0) temp += 4194303;
            temp >>= 22;
            value = temp - y;
            value += 254;
        }
        MARK(s16, a, 6) = value;
        value = (count << 3) + count;
        b = value << 2;
        c = MARK(u16, b, 4);
        temp = 65532;
        if ((u16)(c + temp) >= 121) continue;
        value = MARK(u16, b, 6);
        if ((u16)(value + temp) >= 121) continue;
        a = (int)gCompassPos;
        __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
        value = *(u16 *)a;
        temp = (u16)gAimOffsetX;
        value += temp;
        MARK(s16, b, 4) = c + value;
        temp = *(u16 *)(a + 4);
        value = (u16)gAimOffsetY;
        temp += value;
        value = MARK(u16, b, 6);
        MARK(s16, b, 6) = value + temp;
        value = i << 2;
        a = value + list;
        temp = *(int *)a;
        if (*(int *)(temp + 36) < 32) {
            value = *(int *)temp;
            MARK(u8, b, 14) = (value + 23) << 3;
            value = *(int *)a;
            c = *(int *)(value + 96);
            MARK(int, b, 32) = c;
            value = *(int *)a;
            temp = *(int *)(value + 92);
            temp -= 0x5a000;
            value = 0xb4000;
            temp = (unsigned)temp > (unsigned)value;
            if (!temp) MARK(int, b, 32) = c + value;
            if (gTrailFrame & 2) {
                a = ((count << 3) + count) << 2;
                value = (int)gCompassMarkers;
                count++;
                b = gGlyphOrderTable;
                gsSortRotatedSprite(a + value, b, 0);
                __asm__(""); /* FAKE(asm): preserve load and argument order */
            }
        } else {
            value = i << 2;
            a = count << 3;
            value += list;
            value = *(int *)value;
            a += count;
            a <<= 2;
            value = *(int *)value;
            count++;
            c = 0;
            __asm__("" : : "r"(c)); /* FAKE(asm): preserve load and argument order */
            MARK(int, a, 32) = 0;
            MARK(u8, a, 14) = (value + 23) << 3;
            b = gGlyphOrderTable;
            value = (int)gCompassMarkers;
            __asm__("" : : "r"(value)); /* FAKE(asm): preserve load and argument order */
            gsSortRotatedSprite(a + value, b, c);
        }
        value = i << 2;
        value += list;
        value = *(int *)value;
        if (*(int *)(value + 60)) visible++;
    } while (++i < 64);
    if (!visible) {
        i = 1;
        list = (int)gFlightObjects;
        __asm__("" : "=r"(list) : "0"(list)); /* FAKE(asm): preserve load and argument order */
        do {
            value = i << 2;
            value += list;
            b = *(int *)value;
            if (*(int *)(b + 68) <= 0) continue;
            if (*(int *)(b + 60) <= 0) continue;
            if (*(int *)(b + 56) <= 0) continue;
            value = opponentDistance(*(int *)list, b);
            temp = value;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            if (value < best) {
                nearest = i;
                best = temp;
            }
        } while (++i < 64);
    }
    if ((gTrailFrame & 1) && nearest > 0) {
        c = (int)angles;
        __asm__("" : : "r"(c)); /* FAKE(asm): preserve load and argument order */
        temp = firstFlightObject;
        value = *(int *)(temp + 72);
        point[1] = 0;
        point[0] = value;
        value = *(int *)(temp + 80);
        point[7] = 0;
        point[6] = 0;
        point[5] = 0;
        point[2] = value;
        value = nearest << 2;
        b = *(int *)((int)gFlightObjects + value);
        getAimAngles(point, b + 72, (int *)c);
        value = angles[1];
        if (value < 0) value = -value;
        if (value < 256) {
            c = 0;
        } else {
            value = angles[1];
            c = value;
            if (value < 0) c = -c;
            c >>= 8;
            c++;
            c >>= 1;
            if (value < 0) c = 8 - c;
        }
        value = 7;
        if ((unsigned)c <= (unsigned)value) {
            static void *const directions[8] = {
                &&north, &&northEast, &&east, &&southEast,
                &&south, &&southWest, &&west, &&northWest
            };
            goto *directions[c]; /* FAKE(goto): preserve indexed dispatch */

north:
            a = (int)gCompassPos;
            __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
            value = *(u16 *)a;
            temp = (u16)gAimOffsetX;
            b = (int)gCompassCenter + 4;
            __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
            value += temp;
            value += 64;
            goto top; /* FAKE(goto): preserve the shared control path */
northEast:
            a = (int)gCompassPos;
            __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
            value = *(u16 *)a;
            temp = (u16)gAimOffsetX;
            b = (int)gCompassCenter + 4;
            __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
            value += temp;
            value += 128;
            goto top; /* FAKE(goto): preserve the shared control path */
east:
            a = (int)gCompassPos;
            __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
            value = *(u16 *)a;
            temp = (u16)gAimOffsetX;
            b = (int)gCompassCenter + 4;
            __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
            value += temp;
            value += 128;
            __asm__("" : : "r"(value)); /* FAKE(asm): preserve load and argument order */
            *(s16 *)b = value;
            value = *(u16 *)(a + 4);
            temp = (u16)gAimOffsetY;
            value += temp;
            __asm__("" : : "r"(value), "i"(1)); /* FAKE(asm): preserve load and argument order */
            value += 64;
            goto setY; /* FAKE(goto): preserve the shared control path */
southEast:
            a = (int)gCompassPos;
            __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
            value = *(u16 *)a;
            temp = (u16)gAimOffsetX;
            b = (int)gCompassCenter + 4;
            __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
            value += temp;
            value += 128;
            __asm__("" : : "r"(value)); /* FAKE(asm): preserve load and argument order */
            *(s16 *)b = value;
            value = *(u16 *)(a + 4);
            temp = (u16)gAimOffsetY;
            value += temp;
            __asm__("" : : "r"(value), "i"(2)); /* FAKE(asm): preserve load and argument order */
            value += 128;
            goto setY; /* FAKE(goto): preserve the shared control path */
south:
            a = (int)gCompassPos;
            __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
            value = *(u16 *)a;
            temp = (u16)gAimOffsetX;
            b = (int)gCompassCenter + 4;
            __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
            value += temp;
            value += 64;
            __asm__("" : : "r"(value)); /* FAKE(asm): preserve load and argument order */
            *(s16 *)b = value;
            value = *(u16 *)(a + 4);
            temp = (u16)gAimOffsetY;
            value += temp;
            __asm__("" : : "r"(value), "i"(3)); /* FAKE(asm): preserve load and argument order */
            value += 128;
            goto setY; /* FAKE(goto): preserve the shared control path */
southWest:
            a = (int)gCompassPos;
            __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
            value = *(u16 *)a;
            temp = (u16)gAimOffsetX;
            b = (int)gCompassCenter + 4;
            __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
            value += temp;
            __asm__("" : : "r"(value)); /* FAKE(asm): preserve load and argument order */
            *(s16 *)b = value;
            value = *(u16 *)(a + 4);
            temp = (u16)gAimOffsetY;
            value += temp;
            __asm__("" : : "r"(value), "i"(4)); /* FAKE(asm): preserve load and argument order */
            value += 128;
            goto setY; /* FAKE(goto): preserve the shared control path */
west:
            a = (int)gCompassPos;
            __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
            value = *(u16 *)a;
            temp = (u16)gAimOffsetX;
            b = (int)gCompassCenter + 4;
            __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
            value += temp;
            __asm__("" : : "r"(value)); /* FAKE(asm): preserve load and argument order */
            *(s16 *)b = value;
            value = *(u16 *)(a + 4);
            temp = (u16)gAimOffsetY;
            value += temp;
            __asm__("" : : "r"(value), "i"(5)); /* FAKE(asm): preserve load and argument order */
            value += 64;
            goto setY; /* FAKE(goto): preserve the shared control path */
northWest:
            a = (int)gCompassPos;
            __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
            value = *(u16 *)a;
            temp = (u16)gAimOffsetX;
            b = (int)gCompassCenter + 4;
            __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
            value += temp;
top:
            __asm__("" : : "r"(value)); /* FAKE(asm): preserve load and argument order */
            *(s16 *)b = value;
            value = *(u16 *)(a + 4);
            temp = (u16)gAimOffsetY;
            value += temp;
setY:
            *(s16 *)(b + 2) = value;
        }
        a = (int)gCompassCenter + 32;
        __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
        temp = (c << 1) + c;
        value = (temp << 4) - temp;
        *(int *)a = value << 12;
        b = gGlyphOrderTable;
        gsSortRotatedSprite(a - 32, b, 0);
    }
    a = (int)gCompassFace + 14;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    *(u8 *)a = x;
    *(u8 *)(a + 1) = y;
    b = (int)gCompassPos;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    value = *(u16 *)b;
    temp = (u16)gAimOffsetX;
    *(s16 *)(a - 10) = value + temp;
    value = *(u16 *)(b + 4);
    temp = (u16)gAimOffsetY;
    b = gGlyphOrderTable;
    c = 1;
    __asm__("" : : "r"(c)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)(a - 8) = value + temp;
    GsSortSprite(a - 14, b, c);
}
