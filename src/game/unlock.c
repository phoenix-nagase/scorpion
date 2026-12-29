#include "types.h"

typedef struct {
    u8 pad[0x148];
    int unlocks;
} Campaign;
extern u8 *gDiscBase;
extern int gMissionMode;
extern int gCampaignStage;
extern int gDifficulty;
extern u8 gMissionFlags[];

void awardCampaignUnlocks(void) {
    int complete = 1;
    int i;
    if (gMissionMode == 2 && gCampaignStage == 19) {
        for (i = 1; i < 18; i++) {
            if (!gMissionFlags[i]) {
                complete = 0;
            }
        }
        switch (gDifficulty) {
        case 0:
            if (complete) {
                ((Campaign *)gDiscBase)->unlocks |= 0x40000;
            }
            break;
        case 1:
            if (complete) {
                ((Campaign *)gDiscBase)->unlocks |= 0xC0000;
            } else {
                ((Campaign *)gDiscBase)->unlocks |= 0x40000;
            }
            break;
        case 2:
            ((Campaign *)gDiscBase)->unlocks |= 0xE0000;
        }
    }
}
