#include "campaign.h"

extern CampaignState *gSelectionState;

void setSelectionDifficulty(void) {
    gSelectionState->field11C = 2;
    __asm__(""); /* FAKE(asm): complete store before return */
}
