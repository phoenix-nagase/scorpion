#include "types.h"

extern u8 gMoviePadOne, gMoviePadTwo, gMoviePadOneHi, gMoviePadOneLo, gMoviePadTwoHi, gMoviePadTwoLo;
int *gMoviePadIO = (int *)0x1F801070;
char gMoviePadInitError[32] = "PadInit: unsupported mode %d\n";
char gMoviePadCheckError[32] = "PadStatus: unsupported mode %d\n";

__asm__(".set noat"); /* FAKE(asm): use register 1 for controller masks and comparisons. */
int readMoviePad(int index) {
    register int *port __asm__("$3") = gMoviePadIO; /* FAKE(asm): preserve register allocation */
    register int mask __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int tmp __asm__("$14"); /* FAKE(asm): preserve register allocation */
    register int value __asm__("$15"); /* FAKE(asm): preserve register allocation */
    register int disconnected __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int other __asm__("$24"); /* FAKE(asm): preserve register allocation */
    register int hi __asm__("$25"); /* FAKE(asm): preserve register allocation */
    register int lo __asm__("$9"); /* FAKE(asm): preserve register allocation */
    register int high __asm__("$8"); /* FAKE(asm): preserve register allocation */
    register int first __asm__("$10"); /* FAKE(asm): preserve register allocation */
    register int h1 __asm__("$12"); /* FAKE(asm): preserve register allocation */
    register int l1 __asm__("$15"); /* FAKE(asm): preserve register allocation */
    register int high1 __asm__("$13"); /* FAKE(asm): preserve register allocation */
    register int pair __asm__("$11"); /* FAKE(asm): preserve register allocation */

    register int at __asm__("$1"); /* FAKE(asm): preserve register allocation */

    at = -2;
    __asm__ volatile("" : "=r"(at) : "0"(at)); /* FAKE(asm): preserve load and argument order */
    tmp = port[1];
    index &= 0xFFFF;
    value = tmp & at;
    at = 1;
    __asm__ volatile("" : "=r"(at) : "0"(at)); /* FAKE(asm): preserve load and argument order */
    mask = -1;
    port[1] = value;
    if (index == at) {
        other = gMoviePadTwo;
        disconnected = 255;
        if (other == disconnected) {
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            mask = 0xFFFF;
        } else {
            hi = gMoviePadTwoHi;
            lo = gMoviePadTwoLo;
            high = hi << 8;
            mask = high | lo;
        }
        first = gMoviePadOne;
        if (first == disconnected) {
            mask = (mask << 16) | 0xFFFF;
        } else {
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            h1 = gMoviePadOneHi;
            l1 = gMoviePadOneLo;
            pair = mask << 16;
            high1 = h1 << 8;
            tmp = pair | high1;
            mask = tmp | l1;
        }
    } else {
        at = 2;
        __asm__ volatile("" : "=r"(at) : "0"(at)); /* FAKE(asm): preserve load and argument order */
        if (index != at)
            goto finish; /* FAKE(goto): retain shared dispatch tails. */
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        other = gMoviePadTwoHi;
        lo = gMoviePadTwoLo;
        at = 0xFFFF0000;
        __asm__ volatile("" : "=r"(at) : "0"(at)); /* FAKE(asm): preserve load and argument order */
        hi = other << 8;
        high = hi | at;
        mask = high | lo;
    }
finish:
    first = port[1];
    __asm__("not %0,%1" : "=r"(disconnected) : "r"(mask)); /* FAKE(asm): preserve load and argument order */
    h1 = first | 1;
    port[1] = h1;
    return disconnected;
}

__asm__(".set at"); /* FAKE(asm): restore assembler temporary. */
