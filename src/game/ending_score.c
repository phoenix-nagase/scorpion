#include "types.h"

extern void queueEndingDigit(int, int, int);
extern void queueEndingNumber(int, int, int, int);
extern void gsSortPolygon(void *, int, int);
extern u8 gGlyphHighlight[];
extern int D_8009F344, gEndingAmmo;
extern int gCampaignStage, gGlyphOrderTable, gMissionFactorA, gMissionField120;
extern s8 gDestroyedTargets[];

int drawEndingStep(int rows, int alt) {
    /* FAKE(asm): preserve the original register allocation */
    register int ptr __asm__("$16");
    register int i __asm__("$17");
    register int y __asm__("$18");
    register int x __asm__("$19");
    register int left __asm__("$20") = rows;
    register int mode __asm__("$21") = alt;
    register int extra __asm__("$22") = 0;
    register int delta __asm__("$23");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int d __asm__("$7");
    int subtotal;

    x = 4;
    y = 40;
    {
        u8 prices[23] = {1, 4, 4, 2, 3, 1, 10, 10, 4, 2, 5, 4, 3, 3, 3, 1, 3, 10, 15, 30, 30, 7, 1};
        u8 bonuses[20] = {50, 10, 20, 70, 0, 100, 70, 100, 10, 70, 100, 0, 10, 70, 10, 0, 100, 150, 70, 150};
        u8 costs[16] = {10, 50, 50, 30, 30, 80, 100, 100, 30, 30, 30, 40, 40, 20, 30, 5};
        i = 32;
        do {
            value = gDestroyedTargets[i];
            i++;
            extra += value;
        } while (i < 73);
        value = 19;
        temp = gCampaignStage;
        i = 0;
        if (temp == value) extra = 0;
        subtotal = 0;
        for (;;) {
            goto next; /* FAKE(goto): preserve the shared control path */
check:
            if (i >= 23) goto bonus; /* FAKE(goto): preserve the shared control path */
next:
            if (!gDestroyedTargets[i++]) goto check; /* FAKE(goto): preserve the shared control path */
            i--;
            if (i >= 23) break;
            ptr = (int)prices;
            ptr += i;
            temp = *(u8 *)ptr;
            value = gDestroyedTargets[i];
            temp *= value;
            __asm__("nop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
            a = x + 72;
            b = y;
            c = i + 10;
            value = (temp << 2) + temp;
            temp = value << 2;
            value += temp;
            value <<= 2;
            subtotal += value;
            queueEndingDigit(a, b, c);
            queueEndingDigit(x + 128, y, 34);
            a = x + 152;
            c = gDestroyedTargets[i];
            queueEndingNumber(a, y, c, 0);
            temp = *(u8 *)ptr;
            value = gDestroyedTargets[i];
            temp *= value;
            __asm__("nop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
            a = x + 248;
            b = y;
            d = 0;
            __asm__("" : "=r"(d) : "0"(d)); /* FAKE(asm): preserve load and argument order */
            c = (temp << 2) + temp;
            value = c << 2;
            c += value;
            queueEndingNumber(a, b, c << 2, d);
            queueEndingDigit(x + 256, y, 0);
            queueEndingDigit(x + 264, y, 0);
            i++;
            left--;
            y += 16;
            if (!left) return -1;
        }
bonus:
        if (extra) {
            queueEndingDigit(x + 64, y, 36);
            queueEndingDigit(x + 128, y, 34);
            queueEndingNumber(x + 152, y, extra, 0);
            c = (extra << 5) - extra;
            c = (c << 2) + extra;
            a = x + 248;
            b = y;
            queueEndingNumber(a, b, c << 6, 0);
            queueEndingDigit(x + 256, y, 0);
            queueEndingDigit(x + 264, y, 0);
            left--;
            y += 16;
            if (!left) return -1;
        }
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        i = 0;
        if (!mode) {
            __asm__("" : "=r"(mode) : "0"(mode)); /* FAKE(asm): preserve load and argument order */
            value = gCampaignStage;
            temp = gMissionFactorA;
            i = bonuses[value];
            value = (temp << 5) - temp;
            value = (value << 2) + temp;
            value <<= 3;
            i *= value;
            __asm__("nop" : "=r"(i) : "0"(i)); /* FAKE(asm): retain padding after mflo */
            value = 100;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            i /= value;
            queueEndingDigit(x + 56, y, 35);
            a = x + 248;
            b = y;
            d = 0;
            __asm__("" : "=r"(d) : "0"(d)); /* FAKE(asm): preserve load and argument order */
            queueEndingNumber(a, b, i, d);
            queueEndingDigit(x + 256, y, 0);
            queueEndingDigit(x + 264, y, 0);
            left--;
            y += 24;
            if (!left) {
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                return -1;
            }
        }
        value = (int)&gEndingAmmo;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        temp = *(int *)value;
        a = x + 32;
        value = *(int *)(value - 216);
        b = y;
        c = 37;
        __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
        ptr = temp - value;
        queueEndingDigit(a, b, c);
        delta = -ptr;
        queueEndingNumber(x + 112, y, delta, 1);
        queueEndingDigit(x + 128, y, 34);
        value = gMissionField120;
        mode = (int)costs;
        a = x + 168;
        value = mode + value;
        value = *(u8 *)value;
        b = y;
        d = 1;
        __asm__("" : "=r"(d) : "0"(d)); /* FAKE(asm): preserve load and argument order */
        c = (value << 2) + value;
        value = c << 2;
        c += value;
        queueEndingNumber(a, b, c << 2, d);
        left--;
        if (ptr) {
            value = gMissionField120;
            value = mode + value;
            value = *(u8 *)value;
            ptr = delta * value;
            __asm__("nop" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): retain padding after mflo */
            a = x + 248;
            b = y;
            d = 0;
            __asm__("" : "=r"(d) : "0"(d)); /* FAKE(asm): preserve load and argument order */
            queueEndingNumber(a, b, ptr, d);
            queueEndingDigit(x + 256, y, 0);
        }
        queueEndingDigit(x + 264, y, 0);
        y += 24;
        if (!left) return -1;
        a = (int)gGlyphHighlight + 10;
        __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
        value = y - 121;
        *(s16 *)a = value;
        *(s16 *)(a + 4) = value;
        value = y - 119;
        *(s16 *)(a + 8) = value;
        *(s16 *)(a + 12) = value;
        b = gGlyphOrderTable;
        gsSortPolygon((void *)(a - 10), b, 1);
        if (!--left) return -1;
        value = (extra << 5) - extra;
        value = (value << 2) + extra;
        value <<= 6;
        value = subtotal + value;
        value += i;
        c = value + ptr;
        D_8009F344 = c;
        y += 8;
        if (c) {
            queueEndingNumber(x + 248, y, c, 0);
            queueEndingDigit(x + 256, y, 0);
        }
        queueEndingDigit(x + 264, y, 0);
        return D_8009F344;
    }
}
