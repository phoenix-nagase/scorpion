#include "save.h"

typedef struct { int stage, plane, score, seconds; } ScoreEntry;
extern ScoreEntry gScoreEntries[];
typedef union { SaveBlock block; unsigned words[1019]; } ScoreFile;
extern ScoreFile gScoreFile;
extern int bootPrintf(const char *, ...);
extern const char gScoreCountText[];

int collectScoreEntries(void) {
    int i, j;
    for (i = 0; i < 8; i++) {
        for (j = 17; j >= 0; j--) {
            if (gScoreFile.block.slots[i].flags[j]) break;
        }
        gScoreEntries[i].stage = j;
        gScoreEntries[i].plane = gScoreFile.block.slots[i].ids[gScoreFile.block.slots[i].index & 15] & 15;
        gScoreEntries[i].score = gScoreFile.block.slots[i].progress[1] * 100;
        gScoreEntries[i].seconds = gScoreFile.block.slots[i].progress[0] / 30;
    }
    for (i = 7; i >= 0; i--) {
        if (gScoreEntries[i].stage >= 0) break;
    }
    i++;
    bootPrintf(gScoreCountText, i);
    return i;
}
