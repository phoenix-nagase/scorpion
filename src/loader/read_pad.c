#include "types.h"

extern u8 gLoaderPadBuffer[][16], gLoaderPadTypes[], gLoaderAnalog[][4];
extern u16 gLoaderLastInput[], gLoaderHeld[], gLoaderPressed[];


void readLoaderPad(void) {
    register unsigned i __asm__("$12") = 0; /* FAKE(asm): preserve register allocation */
    register u16 *previous __asm__("$5") = gLoaderLastInput; /* FAKE(asm): preserve register allocation */
    register u16 *pressed __asm__("$8") = gLoaderPressed; /* FAKE(asm): preserve register allocation */
    register u16 *held __asm__("$4") = gLoaderHeld; /* FAKE(asm): preserve register allocation */
    register u8 *type __asm__("$13") = gLoaderPadTypes; /* FAKE(asm): preserve register allocation */
    register int analog __asm__("$7") = 0; /* FAKE(asm): preserve register allocation */
    register u8 *hi __asm__("$9") = gLoaderPadBuffer[0] + 2; /* FAKE(asm): preserve register allocation */
    register u8 *lo __asm__("$11") = hi + 1; /* FAKE(asm): preserve register allocation */
    register u8 *kind __asm__("$10") = hi - 1; /* FAKE(asm): preserve register allocation */
    register int pos __asm__("$6") = 0; /* FAKE(asm): preserve register allocation */
    register int v __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int u __asm__("$3"); /* FAKE(asm): preserve register allocation */

    do {
        if (!*((u8 *)gLoaderPadBuffer + pos)) {
            gLoaderPadTypes[i] = *kind;
            u = *kind;
            switch (u) {
            case 0x41:
                *held = ~((*hi << 8) | *lo);
                __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
                break;
            case 0x23:
                *held = ~((*hi << 8) | *lo);
                *((u8 *)gLoaderAnalog + analog) = *((u8 *)gLoaderPadBuffer + pos + 4);
                *((u8 *)gLoaderAnalog + analog + 1) = *((u8 *)gLoaderPadBuffer + pos + 5);
                *((u8 *)gLoaderAnalog + analog + 2) = *((u8 *)gLoaderPadBuffer + pos + 6);
                *((u8 *)gLoaderAnalog + analog + 3) = *((u8 *)gLoaderPadBuffer + pos + 7);
                break;
            default:
                goto clear; /* FAKE(goto): retain shared dispatch tails. */
            }
            v = *previous;
            u = *held;
            v = ~v;
            v &= u;
            *pressed = v;
            *previous = *held;
        } else {
            gLoaderPadTypes[i] = 0;
clear:
            *held = 0;
            *pressed = 0;
            *previous = 0;
        }
        previous++;
        pressed++;
        held++;
        type++;
        analog += 4;
        hi += 16;
        lo += 16;
        kind += 16;
        pos += 16;
        i++;
    } while (type < gLoaderPadTypes + 2);
}
