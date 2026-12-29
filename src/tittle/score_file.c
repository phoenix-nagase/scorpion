#include "save.h"
#include "title_sprite.h"

typedef union { SaveBlock block; unsigned words[1019]; } ScoreFile;
extern ScoreFile gScoreFile, gScoreFileCheck;
extern SaveSlot gScoreSaveSlot;
extern TitleSprite gTitleTextSprite;
extern volatile u16 gTitlePortPressed;
extern CampaignState *gSharedState;
extern int gScoreWaitState, gScoreWaitFrames, gScoreFileState, gScoreCount, gScoreSlot;
extern const char gScoreAccessLabel[], gScoreFileError[], gScoreReadError[], gScoreCardLabel3[], gScoreCardLabel4[];
extern const char gScoreCardError[], gScoreCardLabel17[], gScoreCardLabel18[], gScoreCardPrompt[], gScoreChangedText[];
extern const char gScoreWriteError[], gScorePadHint4[];
extern void func_80032BF8(int, int, const char *);
extern int bootPrintf(const char *, ...);
extern int prepareSaveFile(void *);
extern int readSaveFile(void *);
extern int writeSaveFile(void *);
extern void validateSaveSlots(SaveBlock *);
extern int saveDataDiffers(const unsigned *, const unsigned *);
extern void readSaveSlot(const SaveBlock *, SaveSlot *, int);
extern void writeSaveSlot(SaveBlock *, const SaveSlot *, int);
extern void restoreCampaign(SaveSlot *);
extern void storeCampaign(SaveSlot *);
extern int collectScoreEntries(void);
extern int updateTitleConfirmation(void);
extern int updateScoreLoad(void);
extern int updateScoreSave(void);
extern void setTitleFont(int, short, short, short, short, short, short, short, int, u8);
extern u16 drawTitleString(int, int, const char *);

int waitScoreFrames(int frames, short buttons) {
    switch (gScoreWaitState) {
    case 0:
        gScoreWaitFrames = frames;
        gScoreWaitState++;
        break;
    case 1:
        if (--gScoreWaitFrames < 0 || (gTitlePortPressed & buttons)) {
            gScoreWaitFrames = 0;
            gScoreWaitState = 0;
            return 1;
        }
        break;
    }
    return 0;
}

int updateScoreFile(int writing) {
    int result;
    gTitleTextSprite.attr = 0x80000000;
    switch (gScoreFileState) {
    case -1:
        func_80032BF8(224, 200, gScoreAccessLabel);
        if (waitScoreFrames(10, 0)) {
            result = prepareSaveFile(&gScoreFile);
            gScoreFileState = 1;
            if (result < 0) {
                bootPrintf(gScoreFileError);
                result = -result;
                gScoreFileState = result + 1;
            }
        }
        break;
    case 0:
        if (!gSharedState->flags[0] && writing) {
            gScoreFileState = 18;
            break;
        }
        func_80032BF8(224, 200, gScoreAccessLabel);
        if (waitScoreFrames(10, 0)) {
            gScoreFileState++;
            result = readSaveFile(&gScoreFile);
            if (result < 0) {
                bootPrintf(gScoreReadError);
                result = -result;
                gScoreFileState = result + 1;
            }
        }
        break;
    case 1:
        validateSaveSlots(&gScoreFile.block);
        gScoreCount = collectScoreEntries();
        gScoreFileState = 20;
        gScoreSlot = gScoreCount;
        break;
    case 3:
        if (waitScoreFrames(360, 0x820)) gScoreFileState = 23;
        else func_80032BF8(192, 200, gScoreCardLabel3);
        break;
    case 4:
        if (waitScoreFrames(180, 0)) gScoreFileState = 19;
        else func_80032BF8(192, 200, gScoreCardLabel4);
        break;
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        if (waitScoreFrames(360, 0x820)) gScoreFileState = 23;
        else func_80032BF8(176, 200, gScoreCardError);
        break;
    case 17:
        if (waitScoreFrames(360, 0x820)) gScoreFileState = 23;
        else func_80032BF8(128, 200, gScoreCardLabel17);
        break;
    case 18:
        if (waitScoreFrames(360, 0x820)) gScoreFileState = 23;
        else func_80032BF8(192, 200, gScoreCardLabel18);
        break;
    case 19:
        func_80032BF8(144, 200, gScoreCardPrompt);
        result = updateTitleConfirmation();
        if (result == 1) gScoreFileState = -1;
        if (result == 2) gScoreFileState = 23;
        break;
    case 20:
        switch (writing) {
        case 0: gScoreFileState += updateScoreLoad(); break;
        case 1: gScoreFileState += updateScoreSave(); break;
        }
        break;
    case 21:
        if (gScoreSlot == -1) {
            gScoreFileState = 23;
            break;
        }
        switch (writing) {
        case 0:
            func_80032BF8(224, 200, gScoreAccessLabel);
            if (waitScoreFrames(1, 0)) {
                result = readSaveFile(&gScoreFileCheck);
                if (result < 0) {
                    bootPrintf(gScoreReadError);
                    result = -result;
                    gScoreFileState = result + 1;
                    break;
                }
                validateSaveSlots(&gScoreFileCheck.block);
                if (saveDataDiffers(gScoreFile.words, gScoreFileCheck.words)) {
                    bootPrintf(gScoreChangedText);
                    gScoreFileState = 1;
                    gScoreFile = gScoreFileCheck;
                    break;
                }
                readSaveSlot(&gScoreFile.block, &gScoreSaveSlot, gScoreSlot);
                restoreCampaign(&gScoreSaveSlot);
                gScoreFileState++;
            }
            break;
        case 1:
            func_80032BF8(224, 200, gScoreAccessLabel);
            if (waitScoreFrames(1, 0)) {
                result = readSaveFile(&gScoreFileCheck);
                if (result < 0) {
                    bootPrintf(gScoreReadError);
                    result = -result;
                    gScoreFileState = result + 1;
                    break;
                }
                validateSaveSlots(&gScoreFileCheck.block);
                if (saveDataDiffers(gScoreFile.words, gScoreFileCheck.words)) {
                    bootPrintf(gScoreChangedText);
                    gScoreFileState = 1;
                    gScoreFile = gScoreFileCheck;
                    break;
                }
                storeCampaign(&gScoreSaveSlot);
                writeSaveSlot(&gScoreFile.block, &gScoreSaveSlot, gScoreSlot);
                result = writeSaveFile(&gScoreFile);
                if (result < 0) {
                    bootPrintf(gScoreWriteError);
                    result = -result;
                    gScoreFileState = result + 1;
                    break;
                }
                gScoreFileState++;
            }
            break;
        }
        break;
    case 22:
        if (waitScoreFrames(60, 0x820)) gScoreFileState++;
        else {
            setTitleFont(10, 0, 0, 32, 16, 0, 480, 8192, 0, 127);
            drawTitleString(288, 208, gScorePadHint4);
        }
        break;
    default:
        gScoreFileState = 0;
        return 1;
    }
    return 0;
}

extern int gScoreRunState, gScoreRunDelay, gScoreRunResult, gScoreWriting;

int runScoreFile(void) {
    int result;
    if (gScoreRunResult) {
        if (!gScoreRunDelay) gScoreRunDelay = 2;
        if (!--gScoreRunDelay) {
            result = gScoreRunResult;
            gScoreRunResult = 0;
            gScoreRunDelay = 0;
            return result;
        }
        return 0;
    }
    switch (gScoreRunState) {
    case 0: gScoreRunState++; break;
    case 1: gScoreRunState += updateScoreFile(gScoreWriting); break;
    case 2:
        gScoreRunState = 0;
        gScoreRunResult = 1;
        break;
    }
    return 0;
}
