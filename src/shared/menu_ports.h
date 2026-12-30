#include "types.h"

extern u8 gPadBuffers[2][16], gScorePadType[], gTitlePadAxes[][4];
extern volatile u16 gMenuPortHeld[];
extern u16 gTitlePortPressed[];
extern u16 gMenuPortPrevious[];
extern unsigned gMenuPadHeld, gMenuPadEvents;

#define READ_BUTTONS() \
    gMenuPortHeld[i] = ~(({ unsigned hi = gPadBuffers[i][2] << 8; \
        __asm__("" : "=r"(hi) : "0"(hi)); /* FAKE(asm): shift the high byte before reading the low one */ \
        hi; }) | gPadBuffers[i][3])
#define PRESSED() \
    gTitlePortPressed[i] = ~gMenuPortPrevious[i] & gMenuPortHeld[i]; \
    gMenuPortPrevious[i] = gMenuPortHeld[i]

void readMenuPads(void) {
    unsigned i;
    register volatile u16 *half __asm__("$2"); /* FAKE(asm): keep the port address in v0 */
    for (i = 0; i < 2; i++) {
        if (!gPadBuffers[i][0]) {
            gScorePadType[i] = gPadBuffers[i][1];
            switch (({ register int type __asm__("$4") = gPadBuffers[i][1]; type; })) { /* FAKE(asm): retain pad type in a0 */
            case 0x41:
                READ_BUTTONS();
                PRESSED();
                break;
            case 0x23:
                READ_BUTTONS();
                gTitlePadAxes[i][0] = gPadBuffers[i][4];
                gTitlePadAxes[i][1] = gPadBuffers[i][5];
                gTitlePadAxes[i][2] = gPadBuffers[i][6];
                gTitlePadAxes[i][3] = gPadBuffers[i][7];
                PRESSED();
                break;
            default:
                goto clear; /* FAKE(goto): share reset with disconnected pads */
            }
        } else {
            __asm__(""); /* FAKE(asm): delay cursor update on disconnect */
            gScorePadType[i] = 0;
clear:
            gMenuPortHeld[i] = 0;
            gTitlePortPressed[i] = 0;
            gMenuPortPrevious[i] = 0;
        }
        __asm__(""); /* FAKE(asm): merge state updates before advancing */
    }
    half = gMenuPortHeld + 1;
    __asm__("" : "=r"(half) : "0"(half)); /* FAKE(asm): retain the second-port base */
    gMenuPadHeld = (((u16 *)gMenuPortHeld)[1] << 16) | half[-1];
    half = gTitlePortPressed + 1;
    __asm__("" : "=r"(half) : "0"(half)); /* FAKE(asm): retain the second-port base */
    gMenuPadEvents = (gTitlePortPressed[1] << 16) | half[-1];
    __asm__(""); /* FAKE(asm): hold the final store before return */
}
