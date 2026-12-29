#include "types.h"

extern u8 gDiscResult[8];
extern int gDiscComplete;

void onDiscReady(int status, u8 *result) {
    int i;

    switch (status) {
    case 1:
        for (i = 0; i < 8; i++) {
            gDiscResult[i] = result[i];
        }
        break;
    case 4:
        gDiscComplete = 1;
        break;
    }
}

extern u16 gDiscPlaylist[25];
extern u8 *gDiscBase;
extern u32 gDiscTrackCount;
extern int gDiscState0, gDiscState1, gDiscState2, gDiscMono;
extern int gDiscState3, gDiscState4, gDiscState5, gDiscState6;
extern u8 *gDiscBuffer;
extern u8 gDiscMix[], gDiscMutedMix[];

void initDiscPlaylist(u16 *ids) {
    u32 i;
    u8 *base;

    for (i = 0; i < 25; i++) {
        /* FAKE(expr): keep the store in the branch delay slot */
        if (!(gDiscPlaylist[i] = ids[i])) {
            break;
        }
    }
    base = gDiscBase;
    gDiscTrackCount = i;
    gDiscState0 = 0;
    gDiscState1 = 0;
    gDiscState2 = 0;
    gDiscComplete = 0;
    gDiscState3 = 0;
    gDiscState4 = 0;
    gDiscState5 = 0;
    gDiscState6 = 0;
    gDiscBuffer = base + 0x1F4;
}

void initDiscMix(void) {
    if (!gDiscMono) {
        gDiscMix[0] = 128;
        gDiscMix[1] = 0;
        gDiscMix[2] = 128;
        gDiscMix[3] = 0;
    } else {
        gDiscMix[0] = 127;
        gDiscMix[1] = 127;
        gDiscMix[2] = 127;
        gDiscMix[3] = 127;
    }
    gDiscMutedMix[0] = 0;
    gDiscMutedMix[1] = 0;
    gDiscMutedMix[2] = 0;
    gDiscMutedMix[3] = 0;
}
