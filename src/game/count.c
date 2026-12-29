#include "flight_object.h"

extern s8 gSurvivingTargets[];
extern s8 gDestroyedTargets[];

void countInitialTargets(void) {
    int i;
    for (i = 0; i < 73; i++) {
        gSurvivingTargets[i] = 0;
        gDestroyedTargets[i] = 0;
    }
    for (i = 0; i < 63; i++) {
        if (gObjects[i].active && gObjects[i].type == 1 && gObjects[i].health > 0) {
            gDestroyedTargets[gObjects[i].model]++;
        }
    }
}

void countDestroyedTargets(void) {
    int i;
    for (i = 0; i < 63; i++) {
        if (gObjects[i].active && gObjects[i].type == 1 && gObjects[i].health > 0) {
            gSurvivingTargets[gObjects[i].model]++;
        }
    }
    for (i = 0; i < 73; i++) {
        gDestroyedTargets[i] -= gSurvivingTargets[i];
        if (gDestroyedTargets[i] < 0) {
            gDestroyedTargets[i] = 0;
        }
    }
}
