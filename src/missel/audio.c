#include "types.h"

extern volatile int gSelectionMusicRequest, gSelectionMusicArgument, gSelectionMusicCurrent;
extern int gSelectionMono, gSelectionMusicEnded, gSelectionMusicFlag, gSelectionMusicCommand, gSelectionMusicIndex, gSelectionMusicMode;
extern u8 gSelectionMusicCdMode;
extern int gSelectionMusicStep, gSelectionMusicSubstep, gSelectionMusicRetry;
extern u8 gSelectionDiscStatus[], gSelectionDiscTrack;
extern unsigned gSelectionTrackCount;
extern u8 *gSelectionTrackInfo;
extern u8 gSelectionMixLL, gSelectionMixLR, gSelectionMixRR, gSelectionMixRL, gSelectionMutedLL, gSelectionMutedLR, gSelectionMutedRR, gSelectionMutedRL;
extern u16 gSelectionTracks[];
extern u8 *gSelectionState;
extern char gSelectionDiscError[];
extern int CdControl(int, u8 *, u8 *), CdControlB(int, u8 *, u8 *), CdSync(int, u8 *);
extern void CdMix(u8 *), setDiscCallback(void (*)(int, u8 *));
extern int bootPrintf(const char *, ...);

void selectionCdCallback(int event, u8 *data) {
    int i;
    switch (event) {
    case 1:
        for (i = 0; i < 8; i++) gSelectionDiscStatus[i] = *data++;
        break;
    case 4:
        gSelectionMusicEnded = 1;
        break;
    }
}

void initSelectionPlaylist(u16 *tracks) {
    unsigned i = 0;
    u16 *out = gSelectionTracks;
    for (; i < 20; i++, tracks++) {
        if (!(*out = *tracks)) break;
        out++;
    }
    gSelectionTrackCount = i;
    gSelectionMusicRequest = 0;
    gSelectionMusicArgument = 0;
    gSelectionMusicCurrent = 0;
    gSelectionMusicEnded = 0;
    gSelectionMusicFlag = 0;
    gSelectionMusicCommand = 0;
    gSelectionMusicIndex = 0;
    gSelectionMusicMode = 0;
    gSelectionTrackInfo = gSelectionState + 500;
}

void initSelectionMix(void) {
    if (!gSelectionMono) {
        gSelectionMixLL = 128;
        gSelectionMixLR = 0;
        gSelectionMixRR = 128;
        gSelectionMixRL = 0;
    } else {
        gSelectionMixLL = 127;
        gSelectionMixLR = 127;
        gSelectionMixRR = 127;
        gSelectionMixRL = 127;
    }
    gSelectionMutedLL = 0;
    gSelectionMutedLR = 0;
    gSelectionMutedRR = 0;
    gSelectionMutedRL = 0;
}

int seekSelectionTrack(void) {
    return CdControl(2, gSelectionTrackInfo + gSelectionTracks[gSelectionMusicIndex] * 16 + 12, 0);
}

int setSelectionCdMode(void) {
    CdMix(&gSelectionMutedLL);
    gSelectionMusicCdMode = 3;
    return CdControl(14, &gSelectionMusicCdMode, 0);
}

int playSelectionTrack(void) {
    u8 track = gSelectionMusicIndex;
    gSelectionDiscTrack = (u8)(track / 10) * 16 + track % 10;
    return CdControlB(3, 0, 0);
}

int pauseSelectionTrack(void) {
    return CdControl(9, 0, 0);
}

void fadeSelectionMix(void) {
    if (gSelectionMixLL) gSelectionMixLL--;
    if (gSelectionMixLR) gSelectionMixLR--;
    if (gSelectionMixRR) gSelectionMixRR--;
    if (gSelectionMixRL) gSelectionMixRL--;
}

void updateSelectionCd(void) {
    if (gSelectionMusicRequest) {
        gSelectionMusicCommand = gSelectionMusicRequest;
        if (gSelectionMusicCommand < 4) {
            gSelectionMusicIndex = gSelectionMusicArgument;
            gSelectionMusicMode = gSelectionMusicCommand;
        }
        gSelectionMusicStep = 0;
        gSelectionMusicSubstep = 0;
        gSelectionMusicRequest = 0;
        gSelectionMusicEnded = 0;
        gSelectionMusicFlag = 0;
    }
    if (CdSync(1, 0) == 5) {
        gSelectionMusicStep = 0;
        gSelectionMusicSubstep = 0;
        gSelectionMusicEnded = 0;
        gSelectionMusicFlag = 0;
        if (!gSelectionMusicRetry) {
            setDiscCallback(0);
            bootPrintf(gSelectionDiscError);
        }
        gSelectionMusicRetry = 240;
        return;
    }
    if (gSelectionMusicRetry) {
        if (!--gSelectionMusicRetry) CdControlB(9, 0, 0);
        return;
    }
    if (gSelectionMusicCommand && CdSync(1, 0) == 2) {
        switch (gSelectionMusicCommand) {
        case 1:
        case 2:
        case 3:
            switch (gSelectionMusicStep) {
            case 0:
                initSelectionMix();
                if (setSelectionCdMode()) gSelectionMusicStep++;
                break;
            case 1:
                if (!seekSelectionTrack()) break;
                gSelectionMusicStep++;
                /* fall through */
            case 2:
                if (playSelectionTrack()) {
                    setDiscCallback(selectionCdCallback);
                    CdMix(&gSelectionMixLL);
                    gSelectionMusicEnded = 0;
                    gSelectionMusicStep++;
                }
                break;
            case 3:
                if (gSelectionMusicEnded) {
                    gSelectionMusicEnded = 0;
                    gSelectionMusicStep++;
                }
                break;
            case 4:
                switch (gSelectionMusicCommand) {
                case 1:
                    gSelectionMusicStep++;
                    break;
                case 3:
                    if (++gSelectionMusicIndex >= gSelectionTrackCount) {
                        gSelectionMusicIndex = 0;
                        gSelectionMusicStep = 5;
                        break;
                    }
                    /* fall through */
                case 2:
                    gSelectionMusicStep = 1;
                    break;
                }
                break;
            case 5:
                if (pauseSelectionTrack()) {
                    gSelectionMusicCommand = 0;
                    gSelectionMusicIndex = 0;
                    gSelectionMusicStep = 0;
                    setDiscCallback(0);
                }
                break;
            }
            break;
        case 4:
            gSelectionMusicStep = 2;
            gSelectionMusicCommand = gSelectionMusicMode;
            break;
        case 5:
            if (!gSelectionMusicSubstep && pauseSelectionTrack()) gSelectionMusicSubstep++;
            break;
        case 6:
            gSelectionMusicCommand = gSelectionMusicMode;
            gSelectionMusicStep = 0;
            if (++gSelectionMusicIndex >= gSelectionTrackCount) gSelectionMusicIndex = 0;
            break;
        case 7:
            gSelectionMusicCommand = gSelectionMusicMode;
            gSelectionMusicStep = 0;
            if (--gSelectionMusicIndex < 0) gSelectionMusicIndex = gSelectionTrackCount - 1;
            break;
        case 8:
            switch (gSelectionMusicSubstep) {
            case 0:
                gSelectionMusicArgument = 128;
                gSelectionMusicSubstep = 1;
                break;
            case 1:
                if (gSelectionMusicArgument) {
                    gSelectionMusicArgument--;
                    fadeSelectionMix();
                    CdMix(&gSelectionMixLL);
                } else {
                    gSelectionMusicStep = 5;
                    gSelectionMusicCommand = gSelectionMusicMode;
                }
                break;
            }
            break;
        }
    }
    gSelectionMusicCurrent = gSelectionMusicIndex;
}

void stopSelectionCd(void) {
    while (!CdControlB(9, 0, 0)) {}
    setDiscCallback(0);
    gSelectionMusicCommand = 0;
    gSelectionMusicIndex = 0;
    gSelectionMusicStep = 0;
}
