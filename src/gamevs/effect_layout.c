#include "types.h"

extern u8 D_8006A3BC;
extern u8 D_8006A3BE;
extern u8 D_8006A3C0;
extern u8 D_8006A3C2;
extern u8 D_8006A3C4;
extern u8 D_8006A3C6;
extern u8 D_80086584;
extern u8 D_80086588;
extern u8 D_8008658C;
extern u8 D_80086594;
extern u8 D_800865C0;
extern u8 D_800865C4;

void loadSelectionLayout(void) {
    register int dst __asm__("$4"); /* FAKE(asm): hold the two strides across the first load */
    register int src __asm__("$3"); /* FAKE(asm): hold the two strides across the first load */
    s32 i, first;

    i = 0;
    do {
        dst = i * 40;
        src = i * 0xC;
        first = *(s16 *)(&D_8006A3BC + src);
        __asm__("" : : "r"(first), "r"(src), "r"(dst)); /* FAKE(asm): hold the two strides across the first load */
        dst = (dst + i) * 4;
        *(int *)(&D_80086584 + dst) = first;
        *(int *)(&D_800865C0 + dst) = *(s16 *)(&D_8006A3BE + src);
        *(int *)(&D_800865C4 + dst) = *(s16 *)(&D_8006A3C0 + src);
        *(int *)(&D_8008658C + dst) = *(s16 *)(&D_8006A3C2 + src);
        *(int *)(&D_80086588 + dst) = *(s16 *)(&D_8006A3C4 + src);
        i += 1;
        *(int *)(&D_80086594 + dst) = *(s16 *)(&D_8006A3C6 + src);
    } while (i < 0x21);
}
