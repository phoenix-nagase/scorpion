#include "campaign.h"

extern volatile CampaignState *gSelectionState;
extern int gSelectionNewWingmen, gSelectionNewAircraft;

void resetSelectionCampaign(void) {
    gSelectionState->progress[1] = 0;
    gSelectionState->progress[2] = 100;
    gSelectionState->progress[3] = 100;
    gSelectionState->field134 = 1;
    gSelectionState->field120 = 0;
    gSelectionState->field124 = 0;
    gSelectionState->field128 = 0;
    gSelectionState->field12C = 0;
    gSelectionState->field130 = 0;
    gSelectionState->field1A4 = 0;
    gSelectionState->field1A8 = 0;
    gSelectionState->flags[0] = 1;
    gSelectionState->flags[1] = 0;
    gSelectionState->flags[2] = 0;
    gSelectionState->flags[3] = 0;
    gSelectionState->flags[4] = 0;
    gSelectionState->flags[5] = 0;
    gSelectionState->flags[6] = 0;
    gSelectionState->flags[7] = 0;
    gSelectionState->flags[8] = 0;
    gSelectionState->flags[9] = 0;
    gSelectionState->flags[10] = 0;
    gSelectionState->flags[11] = 0;
    gSelectionState->flags[12] = 0;
    gSelectionState->flags[13] = 0;
    gSelectionState->flags[14] = 0;
    gSelectionState->flags[15] = 0;
    gSelectionState->flags[16] = 0;
    gSelectionState->flags[17] = 0;
    gSelectionState->count = 1;
    gSelectionState->ids[0] = 0;
    gSelectionState->index = 0;
    gSelectionState->otherCount = 0;
    gSelectionState->otherIndex = 0;
    gSelectionState->secondaryCount = 0;
    gSelectionNewWingmen = 0;
    gSelectionNewAircraft = 0;
    switch (gSelectionState->field11C) {
    case 0:
        gSelectionState->ids[0] = 0;
        gSelectionState->ids[1] = 1;
        gSelectionState->ids[2] = 9;
        gSelectionState->count = 3;
        gSelectionState->secondaryIds[0] = 10;
        gSelectionState->secondaryIds[1] = 4;
        gSelectionState->secondaryCount = 2;
        gSelectionState->progress[1] = 40000;
        break;
    case 1:
        gSelectionState->ids[0] = 0;
        gSelectionState->ids[1] = 1;
        gSelectionState->count = 2;
        gSelectionState->secondaryCount = 0;
        break;
    default:
        gSelectionState->ids[0] = 0;
        gSelectionState->count = 1;
        gSelectionState->secondaryCount = 0;
        break;
    }
}
