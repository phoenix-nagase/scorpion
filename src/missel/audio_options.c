#include "campaign.h"

extern volatile CampaignState *gSelectionState;
int gSelectionNewAircraft, gSelectionNewWingmen;
extern int gSelectionMono;
extern void func_80061124(void), func_80061138(void);

void applySelectionOptions(void) {
    int i;
    if (gSelectionState->progress[4] & 0x40000) {
        for (i = 0; i < 16; i++) gSelectionState->ids[i] = i;
        gSelectionState->count = i;
        gSelectionNewAircraft = 0;
    }
    if (gSelectionState->progress[4] & 0x80000) {
        for (i = 0; i < 16; i++) gSelectionState->otherIds[i] = i;
        gSelectionState->otherCount = i;
        gSelectionNewWingmen = 0;
    }
    if (gSelectionState->options[2]) {
        func_80061124();
        gSelectionMono = 1;
    } else {
        func_80061138();
        gSelectionMono = 0;
    }
    if (gSelectionState->progress[1] > 9999999 || (gSelectionState->progress[4] & 0x10000))
        gSelectionState->progress[1] = 9999999;
}

void selectionMenuHook(void) {
}

extern int gSelectionSounds[][2];
extern void func_80069A28(int, int), func_800616A4(int, int, int, int);

void playSelectionSound(int index, int pan) {
    func_80069A28(gSelectionSounds[index][0], gSelectionSounds[index][1]);
    switch (pan) {
    case 1:
        func_800616A4(gSelectionSounds[index][0], gSelectionSounds[index][1], 127, 0);
        break;
    case 0:
        func_800616A4(gSelectionSounds[index][0], gSelectionSounds[index][1], 127, 127);
        break;
    case 2:
        func_800616A4(gSelectionSounds[index][0], gSelectionSounds[index][1], 0, 127);
        break;
    }
}
