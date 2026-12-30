#include "types.h"

extern int gHudTargetVisible, gObjectOrder[], gFlightObjects[], gDifficulty, gPlayerRotation[];
extern int gVelocityMatrix[], gDropMatrix[], gTerrainView[], gRangeOrigin[], gTargetView;
extern int gTextTableIndex, gTargetBeepFrames, gTargetHudIndex, gLockedFlightIndex, gTargetHudState;
extern int gPressedButtons, gTargetCycleButton, gTargetIconIndex, gTrailFrame, gTargetHudCount, gTargetHudFrame;
extern int gHudMessageState, gAimTable, gGlyphOrderTable, gNearestThreat, gAimOffsetX, gAimOffsetY;
extern u8 gTargetHudIcons[], gTargetHudDigits[], gTargetHudLabels[], gTargetHudMarkers[];
extern u8 gTargetHudLines[], gTargetHudCenter[], gHudIndicators[];
extern void buildObjectRotation(int, int), buildViewRotation(int, int), gsTransposeMatrix(int, int);
extern void gsLoadRotation(int), SetTransMatrix(int), RotTrans(int, int, int);
extern int RotTransPers(int, int, int, int), reserveObjectSlot(int, int), isWithinNarrowCone(int, int);
extern void updateFlightSound(int), stopSoundCue(int), playSoundCueAlt(int, int, int);
extern void drawHudNumber(int, int, int, int, int), GsSortSprite(int, int, int);
extern void GsSortLine(int, int, int), gsSortRotatedSprite(int, int, int);
extern int lookupCosQ12(int), lookupSinQ12(int), pointDistance(int, int), getRelativeAngle(int, int);

#define W(base, off) (*(int *)((int)(base) + (off)))
#define H(base, off) (*(s16 *)((int)(base) + (off)))
#define U(base, off) (*(u16 *)((int)(base) + (off)))
#define B(base, off) (*(u8 *)((int)(base) + (off)))
#define ORDER(idx) W(gObjectOrder, (idx))
#define ICON(idx) W(gObjectOrder, (idx) + 4)
#define STRIDE(dst, n) do { \
    dst = ((n) << 3) + (n); \
    dst <<= 2; \
} while (0)

void drawTargetDisplay(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int ptr __asm__("$16");
    register int i __asm__("$17");
    register int slot __asm__("$18");
    register int list __asm__("$19");
    register int count __asm__("$20") = 0;
    register int one __asm__("$21");
    register int threat __asm__("$22");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int d __asm__("$7");
    register int scale __asm__("$8");
    s16 vec[4], xy[4];
    int pos[4], matrix[8], flags[12];

    gHudTargetVisible = 0;
    i = 0;
    a = 0x80000000;
    temp = -1;
    do {
        STRIDE(value, i);
        W(gTargetHudIcons, value) = a;
        value = i << 3;
        ORDER(value) = temp;
    } while (++i < 20);
    i = 1;
    list = (int)gFlightObjects;
    one = 1;
    do {
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        value = i << 2;
        value += list;
        a = W(value, 0);
        if (!W(a, 48)) goto clear; /* FAKE(goto): preserve the shared control path */
        if (!(W(a, 336) & 1)) goto clear; /* FAKE(goto): preserve the shared control path */
        if (W(a, 0) != one) goto clear; /* FAKE(goto): preserve the shared control path */
        temp = W(a, 4);
        if (temp > 32767) goto clear; /* FAKE(goto): preserve the shared control path */
        temp = W(a, 36);
        if ((unsigned)(temp - 5) < 2 || temp == 7 || temp == 19) {
            temp = gDifficulty;
            if (temp == one) goto medium; /* FAKE(goto): preserve the shared control path */
            if (temp < 2) goto normal; /* FAKE(goto): preserve the shared control path */
            if (temp == 2) goto hard; /* FAKE(goto): preserve the shared control path */
            value = i << 2;
            slot = value + list;
            goto process; /* FAKE(goto): preserve the shared control path */
medium:
            {
                value = i << 2;
                value += list;
                value = W(value, 0);
                value = W(value, 4);
                value = value <= 16384;
                goto distance; /* FAKE(goto): preserve the shared control path */
hard:
                value = i << 2;
                value += list;
                value = W(value, 0);
                value = W(value, 4);
                value = value <= 8192;
distance:
                if (!value) continue;
            }
        }
normal:
        value = i << 2;
        slot = value + list;
process:
        value = W(slot, 0);
        b = (int)gPlayerRotation;
        W(value, 56) = one;
        __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
        value = W(b, 0);
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        vec[0] = value / temp;
        vec[1] = W(b, 4) / temp;
        value = W(b, 8) / temp;
        ptr = (int)matrix;
        a = (int)vec;
        b = ptr;
        __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
        vec[2] = value;
        buildObjectRotation(a, b);
        gsTransposeMatrix(ptr, (int)gVelocityMatrix);
        gsLoadRotation((int)gVelocityMatrix);
        SetTransMatrix((int)gDropMatrix);
        if (gTargetView == one) {
            value = W(slot, 0);
            temp = W(value, 72);
            value = gTerrainView[0];
            temp -= value;
            if (temp < 0) temp += 4095;
            temp >>= 12;
            vec[0] = temp;
            value = i << 2;
            value += list;
            value = W(value, 0);
            temp = W(value, 76);
            value = gTerrainView[1];
            temp -= value;
            if (temp < 0) temp += 4095;
            temp >>= 12;
            vec[1] = temp;
            value = i << 2;
            value += list;
            value = W(value, 0);
            temp = W(value, 80);
            value = gTerrainView[2];
            temp -= value;
        } else {
            value = i << 2;
            value += list;
            value = W(value, 0);
            temp = W(value, 72);
            value = gRangeOrigin[0];
            temp -= value;
            if (temp < 0) temp += 4095;
            temp >>= 12;
            vec[0] = temp;
            value = i << 2;
            value += list;
            value = W(value, 0);
            temp = W(value, 76);
            value = gRangeOrigin[1];
            temp -= value;
            if (temp < 0) temp += 4095;
            temp >>= 12;
            vec[1] = temp;
            value = i << 2;
            value += list;
            value = W(value, 0);
            temp = W(value, 80);
            value = gRangeOrigin[2];
            temp -= value;
        }
        a = (int)vec;
        if (temp < 0) temp += 4095;
        temp >>= 12;
        vec[2] = temp;
        if (RotTransPers(a, (int)xy, (int)flags, (int)(flags + 1)) <= 0) goto clear; /* FAKE(goto): preserve the shared control path */
        if (gTextTableIndex) xy[1] += 240;
        value = (u16)xy[0];
        value -= 160;
        xy[0] = value;
        value = (s16)value;
        if (value < 0) value = -value;
        if (value >= 144) goto clear; /* FAKE(goto): preserve the shared control path */
        value = (u16)xy[1];
        value -= 360;
        xy[1] = value;
        value = (s16)value;
        if (value < 0) value = -value;
        value = value < 104;
        if (!value) goto clear; /* FAKE(goto): preserve the shared control path */
        ptr = i << 2;
        __asm__("" : : "r"(value)); /* FAKE(asm): preserve load and argument order */
        ptr += list;
        __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
        temp = W(ptr, 0);
        value = W(temp, 336);
        a = i;
        b = count;
        __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
        W(temp, 336) = value | 4;
        value = reserveObjectSlot(a, b);
        value <<= 3;
        ORDER(value) = i;
        ICON(value) = count;
        STRIDE(temp, count);
        W(gTargetHudIcons, temp) = 0x40000000;
        U(gTargetHudIcons, temp + 4) = (u16)xy[0] - 8;
        value = (u16)xy[1];
        U(gTargetHudIcons, temp + 16) = 0;
        U(gTargetHudIcons, temp + 6) = value - 8;
        B(gTargetHudIcons, temp + 14) = 176;
        value = W(ptr, 0);
        if (W(value, 4) < 4608) gHudTargetVisible = one;
        value = i << 2;
        ptr = value + list;
        __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
        b = W(ptr, 0);
        value = W(b, 336) & 2;
        __asm__("" : : "r"(value), "r"(count)); /* FAKE(asm): preserve load and argument order */
        count++;
        if (value && isWithinNarrowCone(W(list, 0), b)) {
            temp = W(ptr, 0);
            W(temp, 336) |= 8;
        }
clear:
        value = i << 2;
        value += list;
        a = W(value, 0);
        temp = W(a, 336);
        if (!(temp & 4)) {
            value = temp & ~0x10000;
            W(a, 336) = value;
        }
    } while (++i < 64);
    if (count) {
        value = 15;
        temp = gTargetBeepFrames;
        i = 0;
        if (temp == value) updateFlightSound(25);
        gTargetBeepFrames++;
    } else {
        gTargetBeepFrames = 0;
        i = 0;
    }
    c = (int)gFlightObjects;
    scale = 65536;
    d = 8;
    do {
        value = i << 3;
        value = ORDER(value);
        if (value < 0) continue;
        value <<= 2;
        value += c;
        a = W(value, 0);
        temp = W(a, 336);
        if (!(temp & 4)) continue;
        value = temp & scale;
        if (!value) W(a, 340) = d;
        value = i << 3;
        value = ORDER(value);
        value <<= 2;
        value += c;
        temp = W(value, 0);
        if ((unsigned)W(temp, 340) > 8) W(temp, 340) = 0;
        b = i << 3;
        value = ORDER(b);
        value <<= 2;
        value += c;
        value = W(value, 0);
        a = W(value, 340);
        if (a) {
            value = ICON(b);
            STRIDE(temp, value);
            value = d - a;
            value <<= 9;
            U(gTargetHudIcons, temp + 30) = value;
            U(gTargetHudIcons, temp + 28) = value;
            value = ORDER(b);
            value <<= 2;
            value += c;
            temp = W(value, 0);
            W(temp, 340)--;
        }
        value = i << 3;
        value = ORDER(value);
        value <<= 2;
        value += c;
        temp = W(value, 0);
        value = W(temp, 336);
        W(temp, 336) = value | scale;
    } while (++i < 20);
    temp = (int)&gTargetHudIndex;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    if (W(temp, 0) >= 0) {
        value = gTargetHudIndex;
        value <<= 2;
        value = W(gFlightObjects, value);
        if (!(W(value, 336) & 4)) {
            W(temp, 0) = -1;
            gLockedFlightIndex = -1;
            gTargetHudState = 0;
        }
    }
    a = (int)&gTargetHudIndex;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    temp = W(a, 0);
    if (temp == -1 && count > 0) W(a, 0) = gObjectOrder[0];
    if (gTargetHudIndex >= 0) {
        i = 0;
        a = (int)gFlightObjects;
        do {
            value = i << 3;
            temp = ORDER(value);
            value = gTargetHudIndex;
            if (temp != value) continue;
            scale = 0;
            if (count >= 2) {
                value = gPressedButtons;
                temp = gTargetCycleButton;
                if (value & temp) {
                    if (++i >= count) i = 0;
                    value = i << 3;
                    value = ORDER(value);
                    gTargetHudState = 0;
                    gTargetHudIndex = value;
                    gLockedFlightIndex = -1;
                }
            }
            value = i << 3;
            temp = ICON(value);
            value = gTrailFrame;
            gTargetIconIndex = temp;
            if (value & 1) {
                value = gTargetHudIndex;
                value <<= 2;
                value += a;
                value = W(value, 0);
                if (!W(value, 340)) {
                    STRIDE(value, temp);
                    temp = 0x80000000;
                    W(gTargetHudIcons, value) = temp;
                }
            }
            value = gTargetHudIndex;
            value <<= 2;
            value += a;
            value = W(value, 0);
            temp = W(value, 4);
            value = 10;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            a = temp / value;
            if (a < 10) scale = 6;
            else if (a < 100) scale = 4;
            else if (a < 1000) scale = 2;
            temp = gTargetIconIndex;
            STRIDE(value, temp);
            c = H(gTargetHudIcons, value + 4);
            d = H(gTargetHudIcons, value + 6);
            b = 0;
            __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
            drawHudNumber((int)gTargetHudDigits, b, c + scale, d + 14, a);
            break;
        } while (++i < 20);
    }
    temp = gTargetHudState;
    switch (temp) {
    case 0:
        stopSoundCue(10);
        value = gTargetHudIndex;
        if (value < 0) break;
        value <<= 2;
        value = W(gFlightObjects, value);
        if (!(W(value, 336) & 8)) break;
        value = -8;
        temp = (int)gTargetHudCenter + 4;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        H(temp, 0) = value;
        H(temp, 2) = value;
        gTargetHudCount = 227;
        gTargetHudFrame = 512;
        gTargetHudState = 1;
        break;
    case 1:
        value = gTargetHudIndex;
        if (value < 0) goto cancel; /* FAKE(goto): preserve the shared control path */
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gTargetHudIndex;
        value <<= 2;
        value = W(gFlightObjects, value);
        if (!(W(value, 336) & 8)) {
cancel:
            gTargetHudState = 0;
            stopSoundCue(10);
            break;
        }
        i = gTrailFrame;
        temp = i;
        if (i < 0) i += 3;
        i >>= 2;
        value = i << 2;
        i = temp - value;
        if (i < 2) {
            stopSoundCue(10);
        } else if (i == 2) {
            playSoundCueAlt(10, 80, 80);
        }
        if (!gTargetView) {
            ptr = (int)&gTargetIconIndex;
            __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
            a = W(ptr, 0);
            b = (int)gTargetHudCenter + 4;
            __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
            temp = H(b, 0);
            value = (a << 3) + a;
            a = value << 2;
            value = H(gTargetHudIcons, a + 4);
            temp -= value;
            if (temp < 0) temp = -temp;
            temp = temp < 4;
            if (temp) {
                value = H(b, 2);
                temp = H(gTargetHudIcons, a + 6);
                value -= temp;
                if (value < 0) value = -value;
                if (value < 4) {
                    updateFlightSound(24);
                    value = W(ptr, -4);
                    goto acquired; /* FAKE(goto): preserve the shared control path */
                }
            }
            ptr = (int)gTargetHudCenter + 14;
            __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
            B(ptr, 0) = 224;
            b = gAimTable;
            GsSortSprite(ptr - 14, b, 1);
            temp = gTargetIconIndex;
            a = H(ptr, -10);
            STRIDE(value, temp);
            value = H(gTargetHudIcons, value + 4);
            b = a;
            value += 3;
            a = a < value;
            if (!a) {
                value = b - 3;
                H(ptr, -10) = value;
            } else {
                c = (int)gTargetHudCenter + 4;
                a = H(c, 0);
                STRIDE(value, temp);
                value = H(gTargetHudIcons, value + 4);
                value -= 3;
                b = a;
                if (value >= a) {
                    value = b + 3;
                    H(c, 0) = value;
                }
            }
            temp = gTargetIconIndex;
            c = (int)gTargetHudCenter + 6;
            __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
            a = H(c, 0);
            STRIDE(value, temp);
            value = H(gTargetHudIcons, value + 6);
            b = a;
            value += 3;
            a = a < value;
            if (!a) {
                value = b - 3;
                H(c, 0) = value;
                break;
            }
            a = H(c, 0);
            STRIDE(value, temp);
            value = H(gTargetHudIcons, value + 6);
            value -= 3;
            b = a;
            if (value < a) break;
            value = b + 3;
            H(c, 0) = value;
            break;
        }
        if (gTargetHudCount < 4) {
            updateFlightSound(24);
            value = gTargetHudIndex;
acquired:
            gHudMessageState = 0;
            gLockedFlightIndex = value;
            gTargetHudState = 2;
            stopSoundCue(10);
            playSoundCueAlt(10, 80, 80);
            break;
        }
        value = lookupCosQ12(gTargetHudFrame);
        temp = gTargetHudCount;
        ptr = value * temp;
        __asm__("nop\n\tnop" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): retain padding after mflo */
        if (ptr < 0) ptr += 4095;
        a = gTargetHudFrame;
        ptr >>= 12;
        value = lookupSinQ12(a);
        temp = gTargetHudCount;
        d = value * temp;
        __asm__("nop\n\tnop" : "=r"(d) : "0"(d)); /* FAKE(asm): retain padding after mflo */
        c = -ptr;
        if (d < 0) d += 4095;
        value = gTargetIconIndex;
        STRIDE(temp, value);
        value = U(gTargetHudIcons, temp + 4);
        a = (int)gTargetHudLines + 4;
        __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
        value = c + value;
        U(a, 0) = value + 8;
        value = U(gTargetHudIcons, temp + 6);
        d >>= 12;
        b = -d;
        value = b + value;
        U(a, 2) = value + 8;
        value = U(gTargetHudIcons, temp + 4);
        value = d + value;
        U(a, 4) = value + 8;
        value = U(gTargetHudIcons, temp + 6);
        value = c + value;
        U(a, 6) = value + 8;
        value = U(gTargetHudIcons, temp + 4);
        value = d + value;
        U(a, 16) = value + 8;
        value = U(gTargetHudIcons, temp + 6);
        value = c + value;
        U(a, 18) = value + 8;
        value = U(gTargetHudIcons, temp + 4);
        value = ptr + value;
        U(a, 20) = value + 8;
        value = U(gTargetHudIcons, temp + 6);
        value = d + value;
        U(a, 22) = value + 8;
        value = U(gTargetHudIcons, temp + 4);
        value = ptr + value;
        U(a, 32) = value + 8;
        value = U(gTargetHudIcons, temp + 6);
        value = d + value;
        U(a, 34) = value + 8;
        value = U(gTargetHudIcons, temp + 4);
        value = b + value;
        U(a, 36) = value + 8;
        value = U(gTargetHudIcons, temp + 6);
        value = ptr + value;
        U(a, 38) = value + 8;
        value = U(gTargetHudIcons, temp + 4);
        value = b + value;
        U(a, 48) = value + 8;
        value = U(gTargetHudIcons, temp + 6);
        value = ptr + value;
        U(a, 50) = value + 8;
        value = U(gTargetHudIcons, temp + 4);
        c = c + value;
        U(a, 52) = c + 8;
        value = U(gTargetHudIcons, temp + 6);
        i = 0;
        ptr = (int)gTargetHudLines;
        b = b + value;
        U(a, 54) = b + 8;
        do {
            a = i << 4;
            b = gAimTable;
            GsSortLine(a + ptr, b, 0);
        } while (++i < 4);
        gTargetHudCount -= 11;
        gTargetHudFrame += 102;
        break;
    case 2:
        if (gTargetHudIndex < 0) goto lost; /* FAKE(goto): preserve the shared control path */
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gTargetHudIndex;
        value <<= 2;
        value = W(gFlightObjects, value);
        if (W(value, 4) >= 10240) {
lost:
            gLockedFlightIndex = -1;
            gHudMessageState = 0;
            gTargetHudState = 0;
            break;
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        gLockedFlightIndex = gTargetHudIndex;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gLockedFlightIndex;
        value <<= 2;
        value = W(gFlightObjects, value);
        if (W(value, 36) < 32) {
            value = 30;
            temp = gHudMessageState;
            if (temp == value) {
                updateFlightSound(26);
                __asm__(""); /* FAKE(asm): preserve load and argument order */
            } else {
                temp = 180;
                __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
                __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
                value = gHudMessageState;
                value -= 30;
                temp = value % temp;
                if (!temp) {
                    updateFlightSound(28);
                    __asm__("" : : "r"(count)); /* FAKE(asm): preserve load and argument order */
                } else {
                    temp = 90;
                    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
                    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
                    value = gHudMessageState;
                    value -= 30;
                    temp = value % temp;
                    if (!temp) updateFlightSound(27);
                }
            }
        }
        a = (int)&gTargetIconIndex;
        __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
        value = gHudMessageState;
        temp = W(a, 0);
        gHudMessageState = value + 1;
        STRIDE(value, temp);
        temp = 0x40000000;
        W(gTargetHudIcons, value) = temp;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = W(a, 0);
        STRIDE(value, temp);
        temp = 192;
        B(gTargetHudIcons, value + 14) = temp;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = W(a, 0);
        STRIDE(value, temp);
        B(gTargetHudIcons, value + 15) = 0;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = W(a, 0);
        STRIDE(value, temp);
        temp = 16;
        U(gTargetHudIcons, value + 16) = temp;
    }
    i = 0;
    if (count > 0) {
        slot = (int)gFlightObjects;
        do {
            __asm__(""); /* FAKE(asm): preserve load and argument order */
            a = i << 3;
            value = ORDER(a);
            if (value < 0) continue;
            value <<= 2;
            value += slot;
            value = W(value, 0);
            if (W(value, 36) >= 32) {
                temp = ICON(a);
                STRIDE(value, temp);
                temp = 144;
                B(gTargetHudLabels, value + 14) = temp;
            } else {
                __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
                value = ORDER(a);
                value <<= 2;
                value += slot;
                value = W(value, 0);
                b = W(value, 36);
                if (b < 14) {
                    temp = ICON(a);
                    STRIDE(value, temp);
                    temp = b << 4;
                    B(gTargetHudLabels, value + 14) = temp;
                    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
                    temp = ICON(a);
                    STRIDE(value, temp);
                    temp = 48;
                    goto label; /* FAKE(goto): preserve the shared control path */
                }
                a = i << 3;
                value = ICON(a);
                temp = (value << 3) + value;
                value = ORDER(a);
                value <<= 2;
                value += slot;
                value = W(value, 0);
                value = W(value, 36);
                temp <<= 2;
                value -= 14;
                value <<= 4;
                B(gTargetHudLabels, temp + 14) = value;
            }
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            temp = ICON(a);
            STRIDE(value, temp);
            temp = 56;
label:
            B(gTargetHudLabels, value + 15) = temp;
            a = i << 3;
            value = ICON(a);
            STRIDE(temp, value);
            value = U(gTargetHudIcons, temp + 4);
            U(gTargetHudLabels, temp + 4) = value - 15;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            temp = ICON(a);
            STRIDE(value, temp);
            temp = U(gTargetHudIcons, value + 6);
            U(gTargetHudLabels, value + 6) = temp;
            value = ORDER(a);
            value <<= 2;
            value += slot;
            value = W(value, 0);
            if (W(value, 340)) {
                c = 1;
                value = ICON(a);
                STRIDE(temp, value);
                U(gTargetHudIcons, temp + 4) += 8;
                __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
                value = ICON(a);
                STRIDE(temp, value);
                U(gTargetHudIcons, temp + 6) += 8;
                __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
                value = ICON(a);
                b = gAimTable;
                STRIDE(a, value);
                value = (int)gTargetHudIcons;
                gsSortRotatedSprite(a + value, b, c);
                continue;
            }
            value = gTrailFrame;
            __asm__("" : : "r"(value) : "$4"); /* FAKE(asm): preserve load and argument order */
            ptr = i << 3;
            if (value & 1) {
                __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
                a = i << 3;
                value = ORDER(a);
                value <<= 2;
                value += slot;
                value = W(value, 0);
                if (W(value, 60) > 0) {
                    c = 1;
                    value = ICON(a);
                    STRIDE(temp, value);
                    value = U(gTargetHudIcons, temp + 4);
                    U(gTargetHudMarkers, temp + 4) = value - 15;
                    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
                    value = ICON(a);
                    STRIDE(temp, value);
                    value = U(gTargetHudIcons, temp + 6);
                    U(gTargetHudMarkers, temp + 6) = value + 6;
                    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
                    value = ICON(a);
                    b = gAimTable;
                    STRIDE(a, value);
                    value = (int)gTargetHudMarkers;
                    GsSortSprite(a + value, b, c);
                }
            }
            value = ICON(ptr);
            c = 1;
            b = gAimTable;
            STRIDE(a, value);
            value = (int)gTargetHudIcons;
            GsSortSprite(a + value, b, c);
            value = ICON(ptr);
            c = 1;
            b = gAimTable;
            STRIDE(a, value);
            value = (int)gTargetHudLabels;
            GsSortSprite(a + value, b, c);
        } while (++i < count);
    }
    temp = gLockedFlightIndex;
    i = -1;
    if (temp >= 0) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gLockedFlightIndex;
        value <<= 2;
    } else {
        temp = gNearestThreat;
        if (temp < 0) goto arrow; /* FAKE(goto): preserve the shared control path */
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gNearestThreat;
        value <<= 2;
    }
    value = W(gFlightObjects, value);
    if (!(W(value, 336) & 4)) i = temp;
arrow:
    if (i < 0) return;
    temp = (int)gFlightObjects;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value = i << 2;
    threat = value + temp;
    b = W(threat, 0);
    a = (int)gRangeOrigin;
    slot = getRelativeAngle(a, b + 72);
    vec[1] = 0;
    vec[0] = 0;
    vec[2] = slot;
    ptr = (int)matrix;
    a = (int)vec;
    buildViewRotation(a, ptr);
    gsLoadRotation(ptr);
    SetTransMatrix((int)gDropMatrix);
    vec[0] = 92;
    vec[2] = 0;
    vec[1] = 0;
    list = (int)pos;
    count = (int)(flags + 1);
    a = (int)vec;
    RotTrans(a, list, count);
    one = (int)gHudIndicators + 4;
    i = (int)&gAimOffsetX;
    __asm__("" : "=r"(one), "=r"(i) : "0"(one), "1"(i)); /* FAKE(asm): preserve load and argument order */
    value = *(u16 *)&pos[0];
    temp = U(i, 0);
    ptr = (int)&gAimOffsetY;
    a = (int)vec;
    __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
    U(one, 0) = value + temp;
    value = *(u16 *)&pos[1];
    temp = U(ptr, 0);
    b = list;
    c = count;
    __asm__("" : : "r"(a), "r"(b), "r"(c)); /* FAKE(asm): preserve load and argument order */
    U(one, 2) = value + temp;
    vec[0] = 108;
    vec[2] = 0;
    vec[1] = 0;
    RotTrans(a, b, c);
    value = *(u16 *)&pos[0];
    temp = U(i, 0);
    U(one, 36) = value + temp;
    value = *(u16 *)&pos[1];
    temp = U(ptr, 0);
    U(one, 38) = value + temp;
    temp = (slot << 1) + slot;
    value = (temp << 4) - temp;
    temp = gTargetView;
    value <<= 3;
    W(one, 64) = value;
    W(one, 28) = value;
    if (temp == 1) {
        b = W(threat, 0);
        a = (int)gTerrainView;
        value = pointDistance(a, b + 72);
        temp = 32767;
        temp = temp < value;
        if (temp || !(gTrailFrame & 1)) return;
        a = one - 4;
        b = gGlyphOrderTable;
        goto indicator; /* FAKE(goto): preserve the shared control path */
    }
    temp = 3;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value = gTrailFrame;
    value >>= 2;
    temp = value % temp;
    if (temp) {
        b = gAimTable;
        gsSortRotatedSprite((int)gHudIndicators, b, 1);
    }
    value = gTrailFrame;
    temp = 3;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value >>= 2;
    value--;
    temp = value % temp;
    if (temp) {
        b = gAimTable;
        a = (int)gHudIndicators + 36;
indicator:
        gsSortRotatedSprite(a, b, 1);
    }
}
