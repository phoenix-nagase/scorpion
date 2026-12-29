#include "save.h"
#include "types.h"

typedef union { SaveBlock block; unsigned words[1019]; } ScoreFile;
extern ScoreFile gScoreFile, gScoreFileCheck;
extern SaveSlot gScoreSaveSlot;
extern int gScoreRunDelay;
extern void applySelectionOptions(void);
extern volatile u16 gScorePortPressed[];
extern CampaignState *gSelectionState;
extern int gScoreWaitState, gScoreWaitFrames, gScoreFileState, gScoreCount, gScoreSlot;
extern const char gScoreAccessLabel[], gScoreFileError[], gScoreCardLabel3[], gScoreCardLabel4[];
extern const char gScoreCardError[], gScoreCardLabel17[], gScoreCardLabel18[], gScoreCardPrompt[], gScoreChangedText[];
extern const char gScoreWriteError[], gScorePadHint4[];
extern void func_80028160(int, int, const char *);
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
extern int updateScoreConfirmation(void);
extern int updateScoreLoad(void);
extern int updateScoreSave(void);
extern void func_8003F638(int, int, int, int, int, int, int, int, int, u8);
extern short func_8003F680(int, int, const char *);

int waitScoreFrames(int frames, short buttons) {
    switch (gScoreWaitState) {
    case 0:
        gScoreWaitFrames = frames;
        gScoreWaitState++;
        break;
    case 1:
        if (--gScoreWaitFrames < 0 || (gScorePortPressed[0] & buttons)) {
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
    switch (gScoreFileState) {
    case -1:
        func_80028160(224, 200, gScoreAccessLabel);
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
        if (!gSelectionState->flags[0] && writing) {
            gScoreFileState = 18;
            break;
        }
        func_80028160(224, 200, gScoreAccessLabel);
        if (waitScoreFrames(10, 0)) {
            result = readSaveFile(&gScoreFile);
            gScoreFileState++;
            if (result < 0) {
                bootPrintf(gScoreFileError);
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
        if (waitScoreFrames(600, 0x820)) gScoreFileState = 23;
        else func_80028160(192, 200, gScoreCardLabel3);
        break;
    case 4:
        if (waitScoreFrames(180, 0)) gScoreFileState = 19;
        else func_80028160(192, 200, gScoreCardLabel4);
        break;
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        if (waitScoreFrames(600, 0x820)) gScoreFileState = 23;
        else func_80028160(176, 200, gScoreCardError);
        break;
    case 17:
        if (waitScoreFrames(600, 0x820)) gScoreFileState = 23;
        else func_80028160(128, 200, gScoreCardLabel17);
        break;
    case 18:
        if (waitScoreFrames(600, 0x820)) gScoreFileState = 23;
        else func_80028160(192, 200, gScoreCardLabel18);
        break;
    case 19:
        func_80028160(144, 200, gScoreCardPrompt);
        result = updateScoreConfirmation();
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
            func_80028160(224, 200, gScoreAccessLabel);
            if (waitScoreFrames(10, 0)) {
                result = readSaveFile(&gScoreFileCheck);
                if (result < 0) {
                    bootPrintf(gScoreFileError);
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
                applySelectionOptions();
                gScoreFileState++;
            }
            break;
        case 1:
            func_80028160(224, 200, gScoreAccessLabel);
            if (waitScoreFrames(10, 0)) {
                result = readSaveFile(&gScoreFileCheck);
                if (result < 0) {
                    bootPrintf(gScoreFileError);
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
            func_8003F638(10, 0, 0, 32, 16, 0, 480, 8192, 0, 127);
            func_8003F680(-32, -32, gScorePadHint4);
        }
        break;
    default:
        gScoreFileState = 0;
        gScoreRunDelay = 2;
        return 1;
    }
    return 0;
}
