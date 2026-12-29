#include "types.h"

typedef struct { int x, y, z; } AimPoint;
typedef struct { u8 pad00[0x48]; AimPoint position; } AimObject;
extern int gsLengthRoot(int);

int opponentDistance(AimObject *first, AimObject *b) {
    int result;
    /* FAKE(asm): keep the coordinate deltas live for the length calculation */
    register AimObject *a __asm__("$7") = first;
    register int lhs __asm__("$3");
    register int x __asm__("$4");
    register int y __asm__("$6");
    register int z __asm__("$5");
    register int tmp __asm__("$2");
    lhs = a->position.x;
    tmp = b->position.x;
    x = lhs - tmp;
    if (x < 0) x += 4095;
    lhs = a->position.y;
    tmp = b->position.y;
    y = lhs - tmp;
    x >>= 12;
    if (y < 0) y += 4095;
    lhs = a->position.z;
    tmp = b->position.z;
    z = lhs - tmp;
    y >>= 12;
    if (z < 0) z += 4095;
    z >>= 12;
    if (__builtin_abs(x) + __builtin_abs(y) + __builtin_abs(z) >= 0xB000) {
        __asm__(""); /* FAKE(asm): start the first square in the branch delay */
        result = 0x100000;
    } else {
        x *= x;
        __asm__("nop\n\tnop"); /* FAKE(asm): preserve both padding slots after mflo */
        tmp = y * y;
        __asm__("nop\n\tnop"); /* FAKE(asm): preserve both padding slots after mflo */
        x += tmp;
        tmp = z * z;
        __asm__("nop\n\tnop"); /* FAKE(asm): preserve both padding slots after mflo */
        result = gsLengthRoot(x + tmp);
    }
    return result;
}
