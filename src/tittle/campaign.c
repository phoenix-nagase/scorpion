#include "campaign.h"

extern CampaignState *gSharedState;

void restoreCampaign(SaveSlot *slot) {
    int i, j, k;

    gSharedState->options[0] = slot->options[0];
    gSharedState->options[1] = slot->options[1];
    gSharedState->options[2] = slot->options[2];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 14; k++) {
                gSharedState->bindings[i][j][k] = slot->bindings[i][j][k];
            }
        }
    }
    gSharedState->data[0] = slot->data[0];
    gSharedState->data[1] = slot->data[1];
    gSharedState->data[2] = slot->data[2];
    gSharedState->data[3] = slot->data[3];
    gSharedState->data[4] = slot->data[4];
    gSharedState->data[5] = slot->data[5];
    gSharedState->field11C = slot->field11C;
    gSharedState->progress[0] = slot->progress[0];
    gSharedState->progress[1] = slot->progress[1];
    gSharedState->progress[2] = slot->progress[2];
    gSharedState->progress[3] = slot->progress[3];
    gSharedState->progress[4] = slot->progress[4];
    gSharedState->count = slot->count;
    if (gSharedState->count > 16) {
        gSharedState->count = 16;
    }
    gSharedState->index = slot->index;
    for (i = 0; i < 16; i++) {
        slot->ids[i] &= 15;
        gSharedState->ids[i] = slot->ids[i];
    }
    gSharedState->otherCount = slot->otherCount;
    if (gSharedState->otherCount > 16) {
        gSharedState->otherCount = 16;
    }
    gSharedState->otherIndex = slot->otherIndex;
    for (i = 0; i < 16; i++) {
        slot->otherIds[i] &= 15;
        gSharedState->otherIds[i] = slot->otherIds[i];
    }
    gSharedState->secondaryCount = slot->secondaryCount;
    if (gSharedState->secondaryCount > 32) {
        gSharedState->secondaryCount = 32;
    }
    for (i = 0; i < 32; i++) {
        slot->secondaryIds[i] &= 15;
        gSharedState->secondaryIds[i] = slot->secondaryIds[i];
    }
    for (i = 0; i < 18; i++) {
        slot->flags[i] &= 1;
        gSharedState->flags[i] = slot->flags[i];
    }
    gSharedState->field1A4 = slot->field1A4;
    gSharedState->field1A8 = slot->field1A8;
    gSharedState->field134 = 1;
    gSharedState->field120 = 0;
    gSharedState->field124 = 0;
    gSharedState->field128 = -1;
    gSharedState->field12C = 0;
}

void storeCampaign(SaveSlot *slot) {
    int i, j, k;

    slot->options[0] = gSharedState->options[0];
    slot->options[1] = gSharedState->options[1];
    slot->options[2] = gSharedState->options[2];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 14; k++) {
                slot->bindings[i][j][k] = gSharedState->bindings[i][j][k];
            }
        }
    }
    slot->data[0] = gSharedState->data[0];
    slot->data[1] = gSharedState->data[1];
    slot->data[2] = gSharedState->data[2];
    slot->data[3] = gSharedState->data[3];
    slot->data[4] = gSharedState->data[4];
    slot->data[5] = gSharedState->data[5];
    slot->field11C = gSharedState->field11C;
    slot->progress[0] = gSharedState->progress[0];
    slot->progress[1] = gSharedState->progress[1];
    slot->progress[2] = gSharedState->progress[2];
    slot->progress[3] = gSharedState->progress[3];
    slot->progress[4] = gSharedState->progress[4];
    if (gSharedState->count > 16) {
        gSharedState->count = 16;
    }
    slot->count = gSharedState->count;
    slot->index = gSharedState->index;
    for (i = 0; i < 16; i++) {
        slot->ids[i] = gSharedState->ids[i];
    }
    if (gSharedState->otherCount > 16) {
        gSharedState->otherCount = 16;
    }
    slot->otherCount = gSharedState->otherCount;
    slot->otherIndex = gSharedState->otherIndex;
    for (i = 0; i < 16; i++) {
        slot->otherIds[i] = gSharedState->otherIds[i];
    }
    if (gSharedState->secondaryCount > 32) {
        gSharedState->secondaryCount = 32;
    }
    slot->secondaryCount = gSharedState->secondaryCount;
    for (i = 0; i < 32; i++) {
        slot->secondaryIds[i] = gSharedState->secondaryIds[i];
    }
    for (i = 0; i < 18; i++) {
        slot->flags[i] = gSharedState->flags[i];
    }
    slot->field1A4 = gSharedState->field1A4;
    slot->field1A8 = gSharedState->field1A8;
    slot->checksum = saveSlotChecksum((const unsigned short *)slot);
}
