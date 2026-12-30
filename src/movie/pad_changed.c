#include "types.h"

extern char gMoviePadCheckError[];
extern u8 gMovieInitialPadOne, gMovieInitialPadTwo, gMoviePadOne[34], gMoviePadTwo[34];
extern void bootPrintf(char *, ...);

int moviePadChanged(int port) {
    /* FAKE(asm): preserve the controller driver register allocation. */
    register int index __asm__("$5") = port;
    register int initial __asm__("$14");
    register int current __asm__("$15");
    register int initial2 __asm__("$24");
    register int current2 __asm__("$25");
    register int result __asm__("$2");
    if (index) {
        bootPrintf(gMoviePadCheckError, index);
        return -1;
    }
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): preserve access order. */
    initial = gMovieInitialPadOne;
    current = gMoviePadOne[0];
    if (initial != current)
        goto changed; /* FAKE(goto): keep the shared return path. */
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): preserve access order. */
    initial2 = gMovieInitialPadTwo;
    current2 = gMoviePadTwo[0];
    if (initial2 == current2)
        goto same; /* FAKE(goto): keep the shared return path. */
changed:
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): preserve access order. */
    return 1;
same:
    result = 0;
    __asm__ volatile("" : "=r"(result) : "0"(result)); /* FAKE(asm): preserve access order. */
    return result;
}
