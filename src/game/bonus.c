#include "types.h"

extern int gMissionMode;
extern int gMissionIndex;
extern u8 gMissionFlags[];
extern int gMissionFactorA;
extern int gMissionFactorB;

void applyMissionBonuses(void) {
    if (gMissionMode == 2) {
        gMissionFlags[gMissionIndex + 1] = 1;
    }
    gMissionFactorA = 100;
    gMissionFactorB = 100;
    if (gMissionFlags[4]) {
        gMissionFactorA += 20;
    }
    if (gMissionFlags[11]) {
        gMissionFactorA += 20;
    }
    if (gMissionFlags[14]) {
        gMissionFactorA += 50;
    }
    if (gMissionFlags[5]) {
        gMissionFactorB -= 10;
    }
    if (gMissionFlags[9]) {
        gMissionFactorB -= 10;
    }
    if (gMissionFlags[14]) {
        gMissionFactorB -= 20;
    }
}
