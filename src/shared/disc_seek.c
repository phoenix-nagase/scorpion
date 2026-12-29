#include "cd.h"

extern int gDiscComplete;
extern u16 gDiscPlaylist[25];
extern u32 gDiscTrackCount;
extern int gDiscState0, gDiscState1, gDiscState2;
extern int gDiscState3, gDiscState4, gDiscState5, gDiscState6;
extern u8 *gDiscBuffer;
extern u8 gDiscMix[], gDiscMutedMix[];

int seekDiscTrack(void) {
    int index = gDiscState5;
    /* FAKE(asm): preserve the playlist load and separate command setup. */
    register int track __asm__("$5") = gDiscPlaylist[index];
    __asm__("" ::: "$4", "$6", "memory");
    {
        /* FAKE(asm): keep the buffer load between the two argument loads. */
        register int cmd __asm__("$4") = 2;
        register u8 *buffer __asm__("$2") = gDiscBuffer;
        __asm__("" : : "r"(cmd), "r"(buffer) : "$6", "memory");
        {
            /* FAKE(asm): reuse the track register for the address. */
            register u8 *arg __asm__("$5") = (u8 *)(track * 16 + (unsigned)buffer);
            return CdControl(cmd, (DiscPos *)(arg + 12), 0);
        }
    }
}
