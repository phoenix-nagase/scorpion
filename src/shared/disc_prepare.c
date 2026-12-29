#include "cd.h"

extern int gDiscComplete;
extern u16 gDiscPlaylist[25];
extern u32 gDiscTrackCount;
extern int gDiscState0, gDiscState1, gDiscState2;
extern int gDiscState3, gDiscState4, gDiscState5, gDiscState6;
extern u8 *gDiscBuffer;
extern u8 gDiscMix[], gDiscMutedMix[];

extern u8 gDiscModeParam[];

int prepareDiscTrack(void) {
    CdMix(gDiscMutedMix);
    gDiscModeParam[0] = 3;
    return CdControl(14, (DiscPos *)gDiscModeParam, 0);
}
