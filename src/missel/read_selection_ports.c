#include "types.h"
extern u8 gPadBuffers[2][16], gScorePadType[], gSelectionPadAxes[][4];
extern volatile u16 gSelectionPadHeld[];
extern u16 gScorePortPressed[], gSelectionPadPrevious[];

void readSelectionPorts(void) {
    register unsigned i __asm__("$12") = 0; /* FAKE(asm): retain the port number */
    u16 *previous = gSelectionPadPrevious;
    u16 *pressed = gScorePortPressed;
    volatile u16 *held = gSelectionPadHeld;
    u8 *type = gScorePadType;
    register unsigned axes __asm__("$7") = 0; /* FAKE(asm): retain the axis offset */
    register u8 *hi __asm__("$9") = &gPadBuffers[0][2]; /* FAKE(asm): retain the high byte pointer */
    register u8 *lo __asm__("$11") = hi + 1; /* FAKE(asm): retain the low byte pointer */
    register u8 *kind __asm__("$10") = hi - 1; /* FAKE(asm): retain the type pointer */
    register unsigned off __asm__("$6") = 0; /* FAKE(asm): retain the packet offset */
    do {
        if (!((u8 *)gPadBuffers)[off]) {
            gScorePadType[i] = *kind;
            switch (*kind) {
            case 0x41:
                *held = ~((*hi << 8) | *lo);
                __asm__(""); /* FAKE(asm): issue the digital button store before branching */
                break;
            case 0x23:
                *held = ~((*hi << 8) | *lo);
                ((u8 *)gSelectionPadAxes)[axes] = ((u8 *)gPadBuffers)[off + 4];
                ((u8 *)gSelectionPadAxes)[axes + 1] = ((u8 *)gPadBuffers)[off + 5];
                ((u8 *)gSelectionPadAxes)[axes + 2] = ((u8 *)gPadBuffers)[off + 6];
                ((u8 *)gSelectionPadAxes)[axes + 3] = ((u8 *)gPadBuffers)[off + 7];
                break;
            default:
                goto clear; /* FAKE(goto): share reset with missing controllers */
            }
            *pressed = ~*previous & *held;
            *previous = *held;
        } else {
            gScorePadType[i] = 0;
clear:
            *held = 0;
            *pressed = 0;
            *previous = 0;
        }

        previous++;
        pressed++;
        held++;
        type++;
        axes += 4;
        hi += 16;
        lo += 16;
        kind += 16;
        off += 16;
        i++;
    } while (type < gScorePadType + 2);
}
