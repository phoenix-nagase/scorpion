#include "cd.h"

extern int gDiscComplete;
extern u16 gDiscPlaylist[25];
extern u32 gDiscTrackCount;
extern int gDiscState0, gDiscState1, gDiscState2;
extern int gDiscState3, gDiscState4, gDiscState5, gDiscState6;
extern u8 *gDiscBuffer;
extern u8 gDiscMix[], gDiscMutedMix[];

extern int gDiscPlayStep, gDiscCommandStep, gDiscErrorDelay;
extern char gDiscErrorFormat[];
int bootPrintf(const char *, ...);
void initDiscMix(void);
void fadeDiscMix(void);
void onDiscReady(u8, u8 *);
int seekDiscTrack(void);
int prepareDiscTrack(void);
int playDiscTrack(void);
int pauseDiscTrack(void);

void updateDiscTrack(void) {
    if (gDiscState0) {
        /* FAKE(asm): reread the command after checking for pending work. */
        __asm__("" ::: "memory");
        gDiscState4 = gDiscState0;
        __asm__(""); /* FAKE(asm): store the active command before testing it. */
        if (gDiscState4 < 4) {
            gDiscState6 = gDiscState4;
            gDiscState5 = gDiscState1;
        }
        gDiscPlayStep = 0;
        gDiscCommandStep = 0;
        gDiscState0 = 0;
        gDiscComplete = 0;
        gDiscState3 = 0;
    }
    if (CdSync(1, 0) == 5) {
        gDiscPlayStep = 0;
        gDiscCommandStep = 0;
        gDiscComplete = 0;
        gDiscState3 = 0;
        if (!gDiscErrorDelay) {
            setDiscCallback(0);
            bootPrintf(gDiscErrorFormat);
        }
        gDiscErrorDelay = 240;
        return;
    }
    if (gDiscErrorDelay) {
        if (!--gDiscErrorDelay)
            CdControlB(9, 0, 0);
        return;
    }
    if (gDiscState4 && CdSync(1, 0) == 2) {
        {
            static void *const targets[] = { &&mode1, &&mode2, &&mode3, &&mode4, &&mode5, &&mode6, &&mode7, &&mode8 };
            unsigned which = gDiscState4 - 1;
            unsigned last = 7;
            /* FAKE(asm): retain the table bound in a register. */
            __asm__("" : "=r"(last) : "0"(last));
            if (last < which) goto done; /* FAKE(goto): preserve both nested jump tables. */
            /* FAKE(asm): prevent moving the wrap and fade blocks before mode1. */
            __asm__("" : : "i"(&&wrap), "i"(&&fade));
            goto *targets[which];
        }
        do {
        mode1:
        mode2:
        mode3:
            {
                static void *const targets[] = { &&step0, &&step1, &&step2, &&step3, &&step4, &&step5 };
                unsigned which = gDiscPlayStep;
                unsigned last = 5;
                /* FAKE(asm): retain the table bound in a register. */
                __asm__("" : "=r"(last) : "0"(last));
                if (last < which) goto done;
                goto *targets[which];
            }
            do {
            step0:
                initDiscMix();
                if (prepareDiscTrack())
                    gDiscPlayStep++;
                break;
            step1:
                if (!seekDiscTrack()) break;
                gDiscPlayStep++;
            step2:
                if (playDiscTrack()) {
                    setDiscCallback(onDiscReady);
                    CdMix(gDiscMix);
                    gDiscComplete = 0;
                    gDiscPlayStep++;
                }
                break;
            step3:
                if (gDiscComplete) {
                    gDiscComplete = 0;
                    gDiscPlayStep++;
                }
                break;
            step4:
                switch (gDiscState4) {
                case 1:
                    gDiscPlayStep++;
                    break;
                case 2:
                    gDiscPlayStep = 1;
                    break;
                case 3:
                    if (++gDiscState5 >= gDiscTrackCount) {
                    wrap:
                        gDiscState5 = 0;
                        gDiscPlayStep = 5;
                    } else {
                        gDiscPlayStep = 1;
                    }
                    break;
                }
                break;
            step5:
                if (pauseDiscTrack()) {
                    gDiscState4 = 0;
                    gDiscState5 = 0;
                    gDiscPlayStep = 0;
                    setDiscCallback(0);
                }
                break;
            } while (0); /* FAKE(block): scope the dispatch exits. */
            break;
        mode4:
            gDiscState4 = gDiscState6;
            gDiscPlayStep = 2;
            break;
        mode5:
            if (!gDiscCommandStep && pauseDiscTrack())
                gDiscCommandStep++;
            break;
        mode6:
            gDiscState4 = gDiscState6;
            gDiscPlayStep = 0;
            if (++gDiscState5 >= gDiscTrackCount)
                gDiscState5 = 0;
            break;
        mode7:
            gDiscState4 = gDiscState6;
            gDiscPlayStep = 0;
            if (--gDiscState5 < 0)
                gDiscState5 = gDiscTrackCount - 1;
            break;
        mode8:
            switch (gDiscCommandStep) {
            case 0:
                gDiscState1 = 128;
                gDiscCommandStep++;
                break;
            case 1:
                if (gDiscState1) {
                fade:
                    /* FAKE(asm): reload the volume at the start of the fade. */
                    __asm__("" ::: "memory");
                    gDiscState1--;
                    fadeDiscMix();
                    CdMix(gDiscMix);
                } else {
                    gDiscState4 = gDiscState6;
                    gDiscPlayStep = 5;
                }
                break;
            }
            break;
        } while (0); /* FAKE(block): scope the dispatch exits. */
    }
done:
    gDiscState2 = gDiscState5;
}

void stopDiscTrack(void) {
    while (!CdControlB(9, 0, 0)) {}
    setDiscCallback(0);
    gDiscState4 = 0;
    gDiscState5 = 0;
    gDiscPlayStep = 0;
}
