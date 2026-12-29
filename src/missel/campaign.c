#include "campaign.h"

extern volatile CampaignState *gSelectionState;

void restoreCampaign(SaveSlot *slot) {
    int i, j, k;

    gSelectionState->options[0] = slot->options[0];
    gSelectionState->options[1] = slot->options[1];
    gSelectionState->options[2] = slot->options[2];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 14; k++) {
                gSelectionState->bindings[i][j][k] = slot->bindings[i][j][k];
            }
        }
    }
    gSelectionState->data[0] = slot->data[0];
    gSelectionState->data[1] = slot->data[1];
    gSelectionState->data[2] = slot->data[2];
    gSelectionState->data[3] = slot->data[3];
    gSelectionState->data[4] = slot->data[4];
    gSelectionState->data[5] = slot->data[5];
    gSelectionState->field11C = slot->field11C;
    gSelectionState->progress[0] = slot->progress[0];
    gSelectionState->progress[1] = slot->progress[1];
    gSelectionState->progress[2] = slot->progress[2];
    gSelectionState->progress[3] = slot->progress[3];
    gSelectionState->progress[4] = slot->progress[4];
    gSelectionState->count = slot->count;
    if (gSelectionState->count > 16) {
        gSelectionState->count = 16;
    }
    gSelectionState->index = slot->index;
    for (i = 0; i < 16; i++) {
        slot->ids[i] &= 15;
        gSelectionState->ids[i] = slot->ids[i];
    }
    gSelectionState->otherCount = slot->otherCount;
    if (gSelectionState->otherCount > 16) {
        gSelectionState->otherCount = 16;
    }
    gSelectionState->otherIndex = slot->otherIndex;
    for (i = 0; i < 16; i++) {
        slot->otherIds[i] &= 15;
        gSelectionState->otherIds[i] = slot->otherIds[i];
    }
    gSelectionState->secondaryCount = slot->secondaryCount;
    if (gSelectionState->secondaryCount > 32) {
        gSelectionState->secondaryCount = 32;
    }
    for (i = 0; i < 32; i++) {
        slot->secondaryIds[i] &= 15;
        gSelectionState->secondaryIds[i] = slot->secondaryIds[i];
    }
    for (i = 0; i < 18; i++) {
        slot->flags[i] &= 1;
        gSelectionState->flags[i] = slot->flags[i];
    }
    gSelectionState->field1A4 = slot->field1A4;
    gSelectionState->field1A8 = slot->field1A8;
    gSelectionState->field134 = 1;
    gSelectionState->field120 = 0;
    gSelectionState->field124 = 0;
    gSelectionState->field128 = -1;
    gSelectionState->field12C = 0;
}

void storeCampaign(SaveSlot *slot) {
    int i, j, k;

    slot->options[0] = gSelectionState->options[0];
    slot->options[1] = gSelectionState->options[1];
    slot->options[2] = gSelectionState->options[2];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 14; k++) {
                slot->bindings[i][j][k] = gSelectionState->bindings[i][j][k];
            }
        }
    }
    slot->data[0] = gSelectionState->data[0];
    slot->data[1] = gSelectionState->data[1];
    slot->data[2] = gSelectionState->data[2];
    slot->data[3] = gSelectionState->data[3];
    slot->data[4] = gSelectionState->data[4];
    slot->data[5] = gSelectionState->data[5];
    slot->field11C = gSelectionState->field11C;
    slot->progress[0] = gSelectionState->progress[0];
    slot->progress[1] = gSelectionState->progress[1];
    slot->progress[2] = gSelectionState->progress[2];
    slot->progress[3] = gSelectionState->progress[3];
    slot->progress[4] = gSelectionState->progress[4];
    if (gSelectionState->count > 16) {
        gSelectionState->count = 16;
    }
    slot->count = gSelectionState->count;
    slot->index = gSelectionState->index;
    for (i = 0; i < 16; i++) {
        slot->ids[i] = gSelectionState->ids[i];
    }
    if (gSelectionState->otherCount > 16) {
        gSelectionState->otherCount = 16;
    }
    slot->otherCount = gSelectionState->otherCount;
    slot->otherIndex = gSelectionState->otherIndex;
    for (i = 0; i < 16; i++) {
        slot->otherIds[i] = gSelectionState->otherIds[i];
    }
    if (gSelectionState->secondaryCount > 32) {
        gSelectionState->secondaryCount = 32;
    }
    slot->secondaryCount = gSelectionState->secondaryCount;
    for (i = 0; i < 32; i++) {
        slot->secondaryIds[i] = gSelectionState->secondaryIds[i];
    }
    for (i = 0; i < 18; i++) {
        slot->flags[i] = gSelectionState->flags[i];
    }
    slot->field1A4 = gSelectionState->field1A4;
    slot->field1A8 = gSelectionState->field1A8;
    slot->checksum = saveSlotChecksum((const unsigned short *)slot);
}
