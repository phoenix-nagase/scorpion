#include "types.h"

extern int gTerrainView[];
extern u8 D_800E620C[], D_800E6300[], D_800E6324[];
void gsSortPolygon(void *, void *, int);
int lookupSinQ12(int);
int lookupCosQ12(int);

#define ON_SCREEN(x, y) ((unsigned)((x) + 167) < 335 && (unsigned)((y) + 157) < 315)
#define SKY(o) (*(s16 *)(D_800E620C + offset + (o)))

void drawVersusHorizon(void *ot, int player) {
    volatile int stack[10]; /* FAKE(expr): force field reload. */
    /* product models the dependency between mult and mflo. The value lives in LO. */
    register int product __asm__("$7"); /* FAKE(asm): preserve register allocation */
    int otherY;
    register int h __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int width __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int cs __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int sn __asm__("$19"); /* FAKE(asm): preserve register allocation */
    register int *view __asm__("$20"); /* FAKE(asm): preserve register allocation */
    register int endY __asm__("$20"); /* FAKE(asm): preserve register allocation */
    register int endX __asm__("$21"); /* FAKE(asm): preserve register allocation */
    register int y __asm__("$22"); /* FAKE(asm): preserve register allocation */
    register int x __asm__("$23"); /* FAKE(asm): preserve register allocation */
    register int v __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int u __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int offset __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int a __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register s16 *quad __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int table __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int z __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int d __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register int e __asm__("$8"); /* FAKE(asm): preserve register allocation */

    stack[0] = (int)ot;
    stack[2] = 0;
    v = player * 7;
    u = v * 28;
    v = (int)gTerrainView;
    view = (int *)(u + v);
    v = view[5];
    u = 360;
    __asm__("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
    v /= u;
    h = v + 199;
    h &= 4095;
    u = -0x60000;
    if (h >= 2048)
        h -= 2048;
    v = view[5];
    u |= 0x6000;
    v += u;
    u = 0xB3FFF;
    u = (unsigned)u < (unsigned)v;
    if (!u) {
        v = h * 823;
        u = v << 2;
        h = u - v;
        if (h < 0) h += 4095;
        u = view[1];
        h >>= 12;
        u /= 1048576;
        v = u - 120;
        h += v;
    } else {
        v = h * 823;
        u = v << 2;
        h = u - v;
        if (h < 0) h += 4095;
        u = view[1];
        h >>= 12;
        u /= 1048576;
        v = u + 120;
        h -= v;
    }
    if (h > 800) h -= 1232;
    u = view[7];
    v = 360;
    __asm__("" : "=r"(v) : "0"(v)); /* FAKE(asm): preserve load and argument order */
    cs = u / v;
    width = cs;
    if ((unsigned)(h + 285) >= 571) {
        u = view[5];
        v = 0xB4000;
        v = v < u;
        quad = (s16 *)(D_800E620C + 128);
        __asm__("" : "=r"(quad) : "0"(quad)); /* FAKE(asm): preserve load and argument order */
        if (v)
            quad = (s16 *)(D_800E620C + 8);
        quad[4] = -160;
        quad[0] = -160;
        quad[3] = -120;
        quad[1] = -120;
        quad[6] = 160;
        quad[2] = 160;
        quad[7] = 120;
        quad[5] = 120;
        table = stack[0];
        gsSortPolygon(quad - 4, (void *)table, 2047);
        return;
    }
    width /= 2048;
    v = width << 11;
    width = cs - v;
    if (width >= 1024) width = 2048 - width;
    if (width < 512) {
        v = 6;
        __asm__("" : "=r"(v) : "0"(v)); /* FAKE(asm): preserve load and argument order */
        v = width / v;
        u = 8192;
        v += 328;
    } else {
        v = 1024 - width;
        u = 3;
        __asm__("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
        v /= u;
        u = 8192;
        v += 228;
    }
    width = u / v;
    sn = lookupSinQ12(cs);
    if (!sn) sn = 1;
    cs = lookupCosQ12(cs);
    if (!cs) cs = 1;
    __asm__("mult %1,%2" : "=r"(product) : "r"(sn), "r"(h) : "hi", "lo"); /* FAKE(asm): preserve load and argument order */
    __asm__ volatile("mflo %0\n\tnop\n\tnop" : "=r"(x) : "r"(product)); /* FAKE(asm): retain padding after mflo */
    if (x < 0) x += 4095;
    __asm__("mult %1,%2" : "=r"(product) : "r"(cs), "r"(h) : "hi", "lo"); /* FAKE(asm): preserve load and argument order */
    __asm__ volatile("mflo %0\n\tnop\n\tnop" : "=r"(y) : "r"(product)); /* FAKE(asm): retain padding after mflo */
    x >>= 12;
    if (y < 0) y += 4095;
    v = view[1];
    h = -v;
    y >>= 12;
    h /= 524288;
    if (h > 128) h = 128;
    u = view[5];
    v = 0x5A000;
    a = v < u;
    v = 0x10DFFF;
    if (v < u) goto normal; /* FAKE(goto): retain shared dispatch tails. */
    v = a & 1;
    __asm__("mult %1,%2" : "=r"(product) : "r"(sn), "r"(h) : "hi", "lo"); /* FAKE(asm): preserve load and argument order */
    if (v) {
        __asm__ volatile("mflo %0\n\tnop\n\tnop" : "=r"(v) : "r"(product)); /* FAKE(asm): retain padding after mflo */
        v /= 4096;
        endX = x - v;
        v = cs * h;
        __asm__("nop\n\tnop" : "=r"(v) : "0"(v)); /* FAKE(asm): retain padding after mflo */
        v /= 4096;
        endY = y - v;
        v = sn;
        if (sn < 0) v = sn + 31;
        v >>= 5;
        stack[4] = x + v;
        v = cs;
        if (cs < 0) v = cs + 31;
        v >>= 5;
        otherY = y + v;
        *(int *)(stack + 6) = sn;
        if (sn < 0) {
            e = sn + 31;
            stack[6] = e;
        }
        d = stack[6];
        d >>= 5;
        stack[6] = d;
        *(int *)(stack + 8) = cs;
        if (cs < 0) {
            e = cs + 31;
            stack[8] = e;
        }
        d = stack[8];
        d >>= 5;
    } else {
normal:
        __asm__ volatile("" : "=r"(h) : "0"(h)); /* FAKE(asm): preserve load and argument order */
        v = sn * h;
        __asm__("nop\n\tnop" : "=r"(v) : "0"(v)); /* FAKE(asm): retain padding after mflo */
        v /= 4096;
        endX = x + v;
        v = cs * h;
        __asm__("nop\n\tnop" : "=r"(v) : "0"(v)); /* FAKE(asm): retain padding after mflo */
        v /= 4096;
        endY = y + v;
        v = sn;
        if (sn < 0) v = sn + 31;
        v >>= 5;
        stack[4] = x - v;
        v = cs;
        if (cs < 0) v = cs + 31;
        v >>= 5;
        otherY = y - v;
        *(int *)(stack + 6) = sn;
        if (sn < 0) {
            e = sn + 31;
            stack[6] = e;
        }
        d = stack[6];
        d >>= 5;
        stack[6] = -d;
        *(int *)(stack + 8) = cs;
        if (cs < 0) {
            e = cs + 31;
            stack[8] = e;
        }
        d = stack[8];
        d >>= 5;
        d = -d;
    }
    sn /= width;
    cs /= width;
    *(int *)(stack + 8) = d;
    if (ON_SCREEN(x, y) || ON_SCREEN(endX, endY)) {
        quad = (s16 *)(D_800E6300 + 8);
        __asm__("" : "=r"(quad) : "0"(quad)); /* FAKE(asm): preserve load and argument order */
        v = x + cs;
        quad[0] = v;
        v = y - sn;
        quad[1] = v;
        v = x - cs;
        quad[4] = v;
        v = y + sn;
        quad[5] = v;
        v = endX + cs;
        quad[8] = v;
        v = endY - sn;
        quad[9] = v;
        v = endX - cs;
        quad[12] = v;
        v = endY + sn;
        quad[13] = v;
        table = stack[0];
        gsSortPolygon(quad - 4, (void *)table, 2047);
    }
    for (;;) {
        e = stack[6];
        d = stack[8];
        h = endX - e;
        width = endY - d;
        if (!ON_SCREEN(h, width) && !ON_SCREEN(endX, endY)) break;
        e = stack[2];
        v = h + cs;
        a = (int)D_800E620C;
        offset = e * 24;
        SKY(8) = v;
        SKY(10) = width - sn;
        SKY(12) = h - cs;
        SKY(14) = width + sn;
        v = endX + cs;
        SKY(16) = v;
        v = endY - sn;
        SKY(18) = v;
        v = endX - cs;
        SKY(20) = v;
        v = endY + sn;
        SKY(22) = v;
        table = stack[0];
        z = 2047;
        __asm__("" : : "r"(z)); /* FAKE(asm): preserve load and argument order */
        gsSortPolygon((void *)(offset + a), (void *)table, z);
        d = stack[2];
        d++;
        stack[2] = d;
        endX = h;
        endY = width;
    }
    if (ON_SCREEN(x, y) || ((unsigned)(v = (e = stack[4]) + 167) < 335 && (unsigned)(otherY + 157) < 315)) {
        quad = (s16 *)(D_800E6324 + 8);
        __asm__("" : "=r"(quad) : "0"(quad)); /* FAKE(asm): preserve load and argument order */
        v = x + cs;
        quad[0] = v;
        v = y - sn;
        quad[1] = v;
        v = x - cs;
        quad[4] = v;
        v = y + sn;
        quad[5] = v;
        d = stack[4];
        v = d + cs;
        quad[8] = v;
        v = otherY - sn;
        quad[9] = v;
        v = d - cs;
        quad[12] = v;
        v = otherY + sn;
        quad[13] = v;
        table = stack[0];
        z = 2047;
        __asm__("" : : "r"(z)); /* FAKE(asm): preserve load and argument order */
        gsSortPolygon(quad - 4, (void *)table, z);
    }
    e = 5;
    stack[2] = e;
    for (;;) {
        d = stack[4];
        e = stack[6];
        h = d + e;
        d = stack[8];
        width = otherY + d;
        if (!ON_SCREEN(h, width)) {
            e = stack[4];
            v = e + 167;
            if ((unsigned)v >= 335) break;
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            if ((unsigned)(otherY + 157) >= 315) break;
        }
        d = stack[2];
        v = h + cs;
        offset = d * 24;
        SKY(8) = v;
        SKY(10) = width - sn;
        SKY(12) = h - cs;
        SKY(14) = width + sn;
        e = stack[4];
        a = (int)D_800E620C;
        v = e + cs;
        SKY(16) = v;
        v = otherY - sn;
        SKY(18) = v;
        v = e - cs;
        SKY(20) = v;
        v = otherY + sn;
        SKY(22) = v;
        table = stack[0];
        z = 2047;
        __asm__("" : : "r"(z)); /* FAKE(asm): preserve load and argument order */
        gsSortPolygon((void *)(offset + a), (void *)table, z);
        d = stack[2];
        d++;
        stack[2] = d;
        stack[4] = h;
        otherY = width;
    }
}
