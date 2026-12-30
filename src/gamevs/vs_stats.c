#include "types.h"

extern void drawHex(int, int, s32, int);
extern s32 D_800DB860;
extern s32 D_800DB878;
extern s32 D_800DB880;
extern s32 D_800DB888;
extern s32 D_800DB890;
extern s32 D_800DB898;
extern s32 D_800DB8A0;
extern s32 D_800DBAEC;

#define SHOW_HEX(y, field) do { \
    register int x __asm__("$4") = -64; /* FAKE(asm): load x first */ \
    register int value __asm__("$6") = (field); /* FAKE(asm): load the value before y */ \
    __asm__("" : "=r"(x), "=r"(value) : "0"(x), "1"(value) : "memory"); /* FAKE(asm): retain argument order */ \
    drawHex(x, (y), value, 8); \
} while (0)

void drawVsStats(void) {
    SHOW_HEX(24, D_800DB860);
    SHOW_HEX(32, D_800DB878);
    SHOW_HEX(40, D_800DB880);
    SHOW_HEX(48, D_800DB888);
    SHOW_HEX(56, D_800DB890);
    SHOW_HEX(64, D_800DB898);
    SHOW_HEX(72, D_800DB8A0);
    SHOW_HEX(80, D_800DBAEC);
}
