#include "cd.h"

extern int gDiscComplete;
extern u16 gDiscPlaylist[25];
extern u32 gDiscTrackCount;
extern int gDiscState0, gDiscState1, gDiscState2;
extern int gDiscState3, gDiscState4, gDiscState5, gDiscState6;
extern u8 *gDiscBuffer;
extern u8 gDiscMix[], gDiscMutedMix[];

extern u8 gDiscTrackBcd;

int playDiscTrack(void) {
    /* FAKE(asm): keep the track byte in the first argument register. */
    register int track __asm__("$4") = *(u8 *)&gDiscState5;

    /* FAKE(asm): retain both hardware divisions by ten. */
    register int divisor __asm__("$2");
    __asm__("" : : "r"(track) : "$2");
    divisor = 10; /* FAKE(asm): retain the divisor in the result register. */
    __asm__("" : "=r"(divisor) : "0"(divisor));
    {
        /* FAKE(asm): keep the BCD digits separate until the final addition. */
        register int tens __asm__("$3") = track / divisor;
        register int ones __asm__("$2") = track % (unsigned)divisor;
        __asm__("" ::: "$6", "memory");
        tens <<= 4;
        tens += ones;
        gDiscTrackBcd = tens;
    }
    return CdControlB(3, 0, 0);
}

int pauseDiscTrack(void) {
    return CdControl(9, 0, 0);
}
