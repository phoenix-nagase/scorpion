#include "types.h"

extern u8 gMoviePadOne[34], gMoviePadTwo[34], gMovieInitialPadOne, gMovieInitialPadTwo;
/* Linker aliases for bytes 1 and 2 of the two buffers and the end of
 * the first buffer. The driver initializes the last 32 bytes in parallel. */
extern u8 gMoviePadOneHi, gMoviePadTwoHi, gMoviePadEnd, gMoviePadA1, gMoviePadB1;
extern int gMoviePadMode;
extern char gMoviePadInitError[];
extern void bootPrintf(char *, ...), biosInitMoviePad(u8 *, int, u8 *, int), biosStartMoviePad(void);

__asm__(".set noat"); /* FAKE(asm): split store addresses through register 1. */
int initMoviePad(int pad) {
    /* FAKE(asm): preserve the controller driver register allocation. */
    register int index __asm__("$5") = pad;
    register u8 *one __asm__("$3");
    register u8 *two __asm__("$4");
    register u8 *end __asm__("$5");
    register int a __asm__("$14");
    register int b __asm__("$15");
    register int c __asm__("$24");
    register int d __asm__("$25");
    register unsigned char value __asm__("$2");
    register int first __asm__("$8");
    register int second __asm__("$9");

    gMoviePadMode = index;
    if (index) {
        bootPrintf(gMoviePadInitError, index);
        return -1;
    }
    biosInitMoviePad(gMoviePadOne, 34, gMoviePadTwo, 34);
    a = 255;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve access order. */
    gMoviePadTwo[0] = a;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): preserve access order. */
    b = 255;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve access order. */
    gMoviePadOne[0] = b;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): preserve access order. */
    c = 255;
    __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve access order. */
    gMoviePadB1 = c;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): preserve access order. */
    d = 255;
    __asm__("" : "=r"(d) : "0"(d)); /* FAKE(asm): preserve access order. */
    gMoviePadA1 = d;
    value = 2;
    __asm__ volatile("" : : "r"(value)); /* FAKE(asm): preserve access order. */
    two = &gMoviePadTwoHi;
    one = &gMoviePadOneHi;
    end = &gMoviePadEnd;
    value = 255;
    __asm__ volatile("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve access order. */
    do {
        two[0] = value;
        one[0] = value;
        two[1] = value;
        one[1] = value;
        two[2] = value;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): preserve access order. */
        one += 4;
        __asm__ volatile("" : "=r"(one) : "0"(one) : "memory"); /* FAKE(asm): preserve access order. */
        one[-2] = value;
        two[3] = value;
        one[-1] = value;
        __asm__ volatile("" : : "r"(two) : "memory"); /* FAKE(asm): preserve access order. */
        two += 4;
    } while (one != end);
    biosStartMoviePad();
    first = gMoviePadOne[0];
    second = gMoviePadTwo[0];
    gMovieInitialPadOne = first;
    gMovieInitialPadTwo = second;
    return 2;
}

__asm__(".set at"); /* FAKE(asm): restore the assembler temporary. */
