#include "campaign.h"


extern volatile CampaignState *gSelectionState;
extern int gSelectionNewWingmen, gSelectionNewAircraft;
extern int gSelectionWingmenEasy[], gSelectionAircraftEasy[], gSelectionWingmenNormal[], gSelectionAircraftNormal[], gSelectionWingmenHard[], gSelectionAircraftHard[];

void advanceSelectionCampaign(void) {
    int i;
    int pad[6]; /* FAKE(pad): preserve the unused stack slots */
    if (gSelectionState->count > 16) gSelectionState->count = 16;
    if (!(gSelectionState->progress[4] & 0x40000) && gSelectionState->count > 8)
        gSelectionState->count = 8;
    if (gSelectionState->otherCount > 16) gSelectionState->otherCount = 16;
    if (gSelectionState->secondaryCount > 32) gSelectionState->secondaryCount = 32;

    if (gSelectionState->count > 0 && gSelectionState->field124 &&
        !(gSelectionState->progress[4] & 0x40000)) {
        for (i = gSelectionState->index; i < gSelectionState->count - 1; i++)
            gSelectionState->ids[i] = gSelectionState->ids[i+1];
        gSelectionState->count--;
        gSelectionState->index = 0;
    }
    if (gSelectionState->field128 != -1 && gSelectionState->otherCount > 0 &&
        gSelectionState->field12C && !(gSelectionState->progress[4] & 0x80000)) {
        for (i = gSelectionState->otherIndex; i < gSelectionState->otherCount - 1; i++)
            gSelectionState->otherIds[i] = gSelectionState->otherIds[i+1];
        gSelectionState->otherCount--;
        gSelectionState->otherIndex = 0;
    }
    if (!gSelectionState->field134) {
        gSelectionState->flags[gSelectionState->field1A8] = 1;
        switch (gSelectionState->field11C) {
        case 0:
            if (!(gSelectionState->progress[4] & 0x80000)) {
                for (i = 0; i < gSelectionWingmenEasy[gSelectionState->field1A8 * 12] && i < 16; i++)
                    gSelectionState->otherIds[gSelectionState->otherCount++] =
                        gSelectionWingmenEasy[gSelectionState->field1A8 * 12 + i + 1];
            }
            if (!(gSelectionState->progress[4] & 0x40000)) {
                for (i = 0; i < gSelectionAircraftEasy[gSelectionState->field1A8 * 12] && i < 32; i++)
                    gSelectionState->secondaryIds[gSelectionState->secondaryCount++] =
                        gSelectionAircraftEasy[gSelectionState->field1A8 * 12 + i + 1];
            }
            gSelectionNewWingmen = gSelectionWingmenEasy[gSelectionState->field1A8 * 12] != 0;
            gSelectionNewAircraft = gSelectionAircraftEasy[gSelectionState->field1A8 * 12] != 0;
            break;
        case 1:
            if (!(gSelectionState->progress[4] & 0x80000)) {
                for (i = 0; i < gSelectionWingmenNormal[gSelectionState->field1A8 * 12] && i < 16; i++)
                    gSelectionState->otherIds[gSelectionState->otherCount++] =
                        gSelectionWingmenNormal[gSelectionState->field1A8 * 12 + i + 1];
            }
            if (!(gSelectionState->progress[4] & 0x40000)) {
                for (i = 0; i < gSelectionAircraftNormal[gSelectionState->field1A8 * 12] && i < 32; i++)
                    gSelectionState->secondaryIds[gSelectionState->secondaryCount++] =
                        gSelectionAircraftNormal[gSelectionState->field1A8 * 12 + i + 1];
            }
            gSelectionNewWingmen = gSelectionWingmenNormal[gSelectionState->field1A8 * 12] != 0;
            gSelectionNewAircraft = gSelectionAircraftNormal[gSelectionState->field1A8 * 12] != 0;
            break;
        default:
            if (!(gSelectionState->progress[4] & 0x80000)) {
                for (i = 0; i < gSelectionWingmenHard[gSelectionState->field1A8 * 12] && i < 16; i++)
                    gSelectionState->otherIds[gSelectionState->otherCount++] =
                        gSelectionWingmenHard[gSelectionState->field1A8 * 12 + i + 1];
            }
            if (!(gSelectionState->progress[4] & 0x80000)) {
                for (i = 0; i < gSelectionAircraftHard[gSelectionState->field1A8 * 12] && i < 32; i++)
                    gSelectionState->secondaryIds[gSelectionState->secondaryCount++] =
                        gSelectionAircraftHard[gSelectionState->field1A8 * 12 + i + 1];
            }
            gSelectionNewWingmen = gSelectionWingmenHard[gSelectionState->field1A8 * 12] != 0;
            gSelectionNewAircraft = gSelectionAircraftHard[gSelectionState->field1A8 * 12] != 0;
            break;
        }
        if (gSelectionState->field1A8 != 1 && gSelectionState->field1A8 != 2 &&
            gSelectionState->field1A8 != 3 && gSelectionState->field1A8 != 11 &&
            gSelectionState->field1A8 != 12 && gSelectionState->field1A8 != 13)
            gSelectionState->field1A4 = gSelectionState->field1A8;
    } else {
        gSelectionNewWingmen = 0;
        gSelectionNewAircraft = 0;
    }
    gSelectionState->field124 = 0;
    gSelectionState->field12C = 0;
    gSelectionState->field134 = 1;
}
