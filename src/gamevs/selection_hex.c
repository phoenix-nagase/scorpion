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
    register int x __asm__("$4") = -140; /* FAKE(asm): load x first */ \
    register int value __asm__("$6") = (field); /* FAKE(asm): load the value before y */ \
    __asm__("" : "=r"(x), "=r"(value) : "0"(x), "1"(value) : "memory"); /* FAKE(asm): retain argument order */ \
    drawHex(x, (y), value, 8); \
} while (0)

void drawSelectionDebug(void) {
    SHOW_HEX(-0x5A, D_800DB860);
    SHOW_HEX(-0x50, D_800DB878);
    SHOW_HEX(-0x46, D_800DB880);
    SHOW_HEX(-0x3C, D_800DB888);
    SHOW_HEX(-0x32, D_800DB890);
    SHOW_HEX(-0x28, D_800DB898);
    SHOW_HEX(-0x1E, D_800DB8A0);
    SHOW_HEX(-0x14, D_800DBAEC);
}
