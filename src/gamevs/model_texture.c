#include "types.h"

#define PACKET_MODE(x) ({ \
    register int n __asm__("$2") = (x); /* FAKE(asm): compare through v0 */ \
    __asm__("" : "=r"(n) : "0"(n)); /* FAKE(asm): keep the last two modes in the loop */ \
    n; \
})


void setModelTexture(u8 *model, u32 page, u32 x, u32 y) {
    u8 *packet = model + 0x28;
    int count = *(int *)(model + 0x20);
    int i;
    int type;

    page <<= 16;
    x >>= 4;
    y = (y & 511) << 6;
    x = (x + y) << 16;
    for (i = 0; i < count; ++i) {
        type = packet[3];
        if (type == 0x24 || type == 0x34 || type == 0x25 || type == 0x35 ||
            type == 0x2C || type == 0x3C || type == PACKET_MODE(0x2D) || type == PACKET_MODE(0x3D)) {
            *(u32 *)(packet + 4) = *(u16 *)(packet + 4) | x;
            *(u32 *)(packet + 8) = *(u16 *)(packet + 8) | page;
        }
        packet += packet[1] * 4 + 4;
    }
}
