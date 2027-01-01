#include "types.h"

typedef struct {
    int mode, field04, field08;
    int useNegcon[2], layout[2], field1C;
    u16 bindings[2][4][14];
    int center[2], minimum[2], maximum[2];
    int field118, difficulty, field120, field124;
    int wingman, wingmanOff, slot, field134;
    int field138, field13C, factorA, factorB;
    int flags, field14C, field150;
    u8 pad154[0x58], missions[18];
    s16 field1BE;
    int next;
} MissionConfig;
extern MissionConfig *gDiscBase;
extern int gCampaignStage, gMissionMode, gWingmanEnabled;
extern int gMissionFactorA, gMissionFactorB, gDifficulty;
extern int gMissionField138, gMissionField13C, gMissionField150;

extern int gCaptionsDisabled;

void saveMissionConfig(void) {
    gDiscBase->field138 = gMissionField138;
    gDiscBase->field13C = gMissionField13C;
    gDiscBase->factorA = gMissionFactorA;
    gDiscBase->factorB = gMissionFactorB;
    gDiscBase->flags &= ~2;
#ifdef REGION_JPN
    gDiscBase->flags |= (gCaptionsDisabled << 1) & 2;
#endif
    switch (gMissionMode) {
    case 2:
        if (gCampaignStage != 19) {
            gDiscBase->mode = 0;
            gDiscBase->next = 5;
            gDiscBase->field134 = 0;
            gDiscBase->field124 = 0;
        } else {
            gDiscBase->mode = 1;
            gDiscBase->next = 1;
            gDiscBase->field1BE = -0x7EFC;
            gDiscBase->missions[0] = 0;
        }
        break;
    case 3:
        gDiscBase->mode = 0;
        gDiscBase->next = 5;
        __asm__(""); /* FAKE(asm): preserve mode stores before setting the return flags */
        gDiscBase->field134 = 1;
        gDiscBase->field124 = 0;
        break;
    default:
        if (gMissionField150 < 2) {
            gDiscBase->mode = 4;
            gDiscBase->next = 4;
            gDiscBase->missions[0] = 0;
        } else {
            gDiscBase->mode = 0;
            gDiscBase->next = 5;
            __asm__(""); /* FAKE(asm): preserve mode stores before setting the return flags */
            gDiscBase->field134 = 1;
            gDiscBase->field124 = 1;
        }
    }
    gDiscBase->wingmanOff = gWingmanEnabled ^ 1;
}
