#include "campaign.h"

extern volatile CampaignState *gSelectionState;
int gSelectionNewAircraft, gSelectionNewWingmen;
extern int gSelectionMono;
extern void enableSoundMono(void), enableSoundStereo(void);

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
        enableSoundMono();
        gSelectionMono = 1;
    } else {
        enableSoundStereo();
        gSelectionMono = 0;
    }
    if (gSelectionState->progress[1] > 9999999 || (gSelectionState->progress[4] & 0x10000))
        gSelectionState->progress[1] = 9999999;
}

void selectionMenuHook(void) {
}

extern int gSelectionSounds[][2];
extern void stopPackedCue(int, int), playPackedCue(int, int, int, int);

void playSelectionSound(int index, int pan) {
    stopPackedCue(gSelectionSounds[index][0], gSelectionSounds[index][1]);
    switch (pan) {
    case 1:
        playPackedCue(gSelectionSounds[index][0], gSelectionSounds[index][1], 127, 0);
        break;
    case 0:
        playPackedCue(gSelectionSounds[index][0], gSelectionSounds[index][1], 127, 127);
        break;
    case 2:
        playPackedCue(gSelectionSounds[index][0], gSelectionSounds[index][1], 0, 127);
        break;
    }
}
