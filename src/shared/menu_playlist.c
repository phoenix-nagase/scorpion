#include "cd.h"

typedef struct { u8 pad[12]; DiscPos pos; } MenuCdEntry;
extern u8 *gSharedState;
extern u8 gMenuCdStatus[8];
extern int gMenuCdComplete;
extern u16 gMenuCdTracks[];
extern int gMenuCdTrackCount;
extern MenuCdEntry *gMenuCdTable;
extern int gMenuCdState, gMenuCdSync, gMenuCdState2, gMenuCdMono;
extern int gMenuCdState3, gMenuCdCommand, gMenuCdIndex, gMenuCdState4;
extern u8 gMenuCdMix0, gMenuCdMix1, gMenuCdMix2, gMenuCdMix3;
extern u8 gMenuCdMuted[4];
extern u8 gMenuCdMuted1, gMenuCdMuted2, gMenuCdMuted3; /* ALIAS: muted mix bytes 1 to 3 are addressed individually */
extern u8 gMenuCdMode;

void menuCdReady(int status, u8 *result) {
    int i;
    switch (status) {
    case 1:
        for (i = 0; i < 8; i++) {
            gMenuCdStatus[i] = result[i];
        }
        break;
    case 4:
        gMenuCdComplete = 1;
        break;
    }
}

void initMenuPlaylist(u16 *tracks) {
    unsigned i;
    for (i = 0; i < 20; i++) {
        /* FAKE(expr): leave the store in the branch delay slot */
        if (!(gMenuCdTracks[i] = tracks[i])) {
            break;
        }
    }
    gMenuCdTrackCount = i;
    gMenuCdTable = (MenuCdEntry *)(gSharedState + 0x1F4);
    gMenuCdState = 0;
    gMenuCdSync = 0;
    gMenuCdState2 = 0;
    gMenuCdComplete = 0;
    gMenuCdState3 = 0;
    gMenuCdCommand = 0;
    gMenuCdIndex = 0;
    gMenuCdState4 = 0;
}

void initMenuCdMix(void) {
    if (!gMenuCdMono) {
        gMenuCdMix0 = 128;
        gMenuCdMix1 = 0;
        gMenuCdMix2 = 128;
        gMenuCdMix3 = 0;
    } else {
        gMenuCdMix0 = 127;
        gMenuCdMix1 = 127;
        gMenuCdMix2 = 127;
        gMenuCdMix3 = 127;
    }
    gMenuCdMuted[0] = 0;
    gMenuCdMuted1 = 0;
    gMenuCdMuted2 = 0;
    gMenuCdMuted3 = 0;
}

int seekMenuTrack(void) {
    return CdControl(2, &gMenuCdTable[gMenuCdTracks[gMenuCdIndex]].pos, 0);
}

int setMenuCdMode(void) {
    CdMix(gMenuCdMuted);
    gMenuCdMode = 3;
    return CdControl(14, (DiscPos *)&gMenuCdMode, 0);
}

int startMenuTrack(void) {
    u8 track = gMenuCdIndex;
    u8 tens = track / 10;
    int temp = (u8)tens << 4;
    gMenuCdStatus[1] = temp + track % 10;
    return CdControlB(3, 0, 0);
}

int pauseMenuTrack(void) {
    return CdControl(9, 0, 0);
}

void fadeMenuTrack(void) {
    if (gMenuCdMix0) gMenuCdMix0--;
    if (gMenuCdMix1) gMenuCdMix1--;
    if (gMenuCdMix2) gMenuCdMix2--;
    if (gMenuCdMix3) gMenuCdMix3--;
}
