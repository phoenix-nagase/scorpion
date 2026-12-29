#include "cd.h"

extern int gMenuCdComplete, gMenuCdTrackCount;
extern volatile int gMenuCdState, gMenuCdSync;
extern int gMenuCdState2, gMenuCdState3, gMenuCdState4;
extern int gMenuCdStep, gMenuCdCommand, gMenuCdIndex;
extern u8 gMenuCdMix0;
extern int gMenuCdFadeStep, gMenuCdRetry;
extern const char gMenuCdErrorText[];

extern void initMenuCdMix(void);
extern int setMenuCdMode(void);
extern int seekMenuTrack(void);
extern int startMenuTrack(void);
extern int pauseMenuTrack(void);
extern void fadeMenuTrack(void);
extern void menuCdReady(int, u8 *);
extern int bootPrintf(const char *, ...);

void updateMenuPlaylist(void) {
    if (gMenuCdState) {
        gMenuCdCommand = gMenuCdState;
        if (gMenuCdCommand < 4) {
            gMenuCdState4 = gMenuCdCommand;
            gMenuCdIndex = gMenuCdSync;
        }
        gMenuCdStep = 0;
        gMenuCdFadeStep = 0;
        gMenuCdState = 0;
        gMenuCdComplete = 0;
        gMenuCdState3 = 0;
    }
    if (CdSync(1, 0) == 5) {
        gMenuCdStep = 0;
        gMenuCdFadeStep = 0;
        gMenuCdComplete = 0;
        gMenuCdState3 = 0;
        if (!gMenuCdRetry) {
            setDiscCallback(0);
            bootPrintf(gMenuCdErrorText);
        }
        gMenuCdRetry = 240;
        return;
    }
    if (gMenuCdRetry) {
        if (!--gMenuCdRetry) CdControlB(9, 0, 0);
        return;
    }
    if (gMenuCdCommand && CdSync(1, 0) == 2) {
        switch (gMenuCdCommand) {
        case 1:
        case 2:
        case 3:
            switch (gMenuCdStep) {
            case 0:
                initMenuCdMix();
                if (setMenuCdMode()) gMenuCdStep++;
                break;
            case 1:
                if (!seekMenuTrack()) break;
                gMenuCdStep++;
                /* fall through */
            case 2:
                if (startMenuTrack()) {
                    setDiscCallback((DiscCallback)menuCdReady);
                    CdMix(&gMenuCdMix0);
                    gMenuCdStep++;
                    gMenuCdComplete = 0;
                }
                break;
            case 3:
                if (gMenuCdComplete) {
                    gMenuCdStep++;
                    gMenuCdComplete = 0;
                }
                break;
            case 4:
                switch (gMenuCdCommand) {
                case 1:
                    gMenuCdStep++;
                    break;
                case 2:
                    gMenuCdStep = 1;
                    break;
                case 3:
                    if ((unsigned)++gMenuCdIndex >= gMenuCdTrackCount) {
                        gMenuCdIndex = 0;
                        gMenuCdStep = 5;
                    } else {
                        gMenuCdStep = 1;
                    }
                    break;
                }
                break;
            case 5:
                if (pauseMenuTrack()) {
                    gMenuCdCommand = 0;
                    gMenuCdIndex = 0;
                    gMenuCdStep = 0;
                    setDiscCallback(0);
                }
                break;
            }
            break;
        case 4:
            gMenuCdCommand = gMenuCdState4;
            gMenuCdStep = 2;
            break;
        case 5:
            if (!gMenuCdFadeStep && pauseMenuTrack()) gMenuCdFadeStep++;
            break;
        case 6:
            gMenuCdCommand = gMenuCdState4;
            gMenuCdStep = 0;
            if ((unsigned)++gMenuCdIndex >= gMenuCdTrackCount) gMenuCdIndex = 0;
            break;
        case 7:
            gMenuCdCommand = gMenuCdState4;
            gMenuCdStep = 0;
            if (--gMenuCdIndex < 0) gMenuCdIndex = gMenuCdTrackCount - 1;
            break;
        case 8:
            switch (gMenuCdFadeStep) {
            case 0:
                gMenuCdSync = 128;
                gMenuCdFadeStep++;
                break;
            case 1:
                if (gMenuCdSync) {
                    gMenuCdSync--;
                    fadeMenuTrack();
                    CdMix(&gMenuCdMix0);
                } else {
                    gMenuCdCommand = gMenuCdState4;
                    gMenuCdStep = 5;
                }
                break;
            }
            break;
        }
    }
    gMenuCdState2 = gMenuCdIndex;
}
