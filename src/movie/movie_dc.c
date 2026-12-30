#include "types.h"

typedef struct VlcEntry { u16 bits, first, second, third; } VlcEntry;
extern unsigned gVlcBits;
extern int gVlcShift, gVlcBlock, gVlcCr, gVlcCb, gVlcY;
extern u16 *gVlcInput;
extern VlcEntry gDcChroma[], gDcLuma[];

int decodeMovieDc(void) {
    register unsigned v __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register unsigned u __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register unsigned a __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register unsigned b __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int dc __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register unsigned bits __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register VlcEntry *entry __asm__("$7"); /* FAKE(asm): preserve register allocation */

    dc = 0;
    if (gVlcBlock < 2) {
        v = ((u8 *)&gVlcBits)[3];
        u = (unsigned)gDcChroma;
        v <<= 3;
    } else {
        v = ((u8 *)&gVlcBits)[3];
        u = (unsigned)gDcLuma;
        v <<= 3;
    }
    entry = (VlcEntry *)(v + u);
    __asm__("" : "=r"(entry) : "0"(entry)); /* FAKE(asm): preserve load and argument order */
    a = entry->bits;
    v = gVlcBits;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    b = entry->bits;
    u = gVlcShift;
    a = v << a;
    b += u;
    v = b & 16;
    gVlcBits = a;
    gVlcShift = b;
    if (v) {
        u = (unsigned)gVlcInput;
        gVlcInput = (u16 *)(u + 2);
        v = *(u16 *)u;
        u = b & 15;
        gVlcShift = u;
        v <<= u;
        gVlcBits = v | a;
    }
    a = entry->first;
    if (a) {
        bits = gVlcBits;
        v = 32 - a;
        u = a - 1;
        dc = bits >> v;
        v = 1;
        b = v << u;
        v = dc < (int)b;
        u = dc + 1;
        if (v) {
            v = b << 1;
            dc = u - v;
        }
        v = gVlcShift;
        b = bits << a;
        gVlcBits = b;
        a += v;
        v = a & 16;
        gVlcShift = a;
        if (v) {
            u = (unsigned)gVlcInput;
            gVlcInput = (u16 *)(u + 2);
            v = *(u16 *)u;
            u = a & 15;
            gVlcShift = u;
            v <<= u;
            gVlcBits = v | b;
        }
    }
    switch (gVlcBlock) {
    case 0:
        v = dc + gVlcCr;
        __asm__("" : "=r"(v) : "0"(v)); /* FAKE(asm): preserve load and argument order */
        dc = v;
        __asm__("" : "=r"(dc) : "0"(dc)); /* FAKE(asm): preserve load and argument order */
        gVlcCr = dc;
        break;
    case 1:
        v = dc + gVlcCb;
        gVlcCb = v;
        dc = v;
        break;
    default:
        v = dc + gVlcY;
        dc = v;
        gVlcY = v;
        break;
    }
    v = gVlcBlock;
    u = 6;
    __asm__("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
    v++;
    gVlcBlock = v;
    if (v == u)
        gVlcBlock = 0;
    return dc << 2;
}
