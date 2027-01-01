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
extern int gMissionFactorA, gMissionFactorB, gDifficulty;
extern int gMissionField138, gMissionField13C, gMissionField150;
extern int gMissionField1C, gControllerLayout, gUseNegcon;
extern int gMissionField120, gSelectedWingman, gMissionSlot;
extern int gCaptionsDisabled, gControllerBindings[];
extern int gTwistCenter, gTwistLowerRange, gTwistUpperRange;
extern u8 gMissionFlags[];

void restoreMissionConfig(void) {
    MissionConfig *saved = gDiscBase;
    int i;
    int diff;
    int use;
    int layout;
    MissionConfig *p;
    int *dest;
    int val;
    int center;
    int low;
    int high;

    gMissionField1C = gDiscBase->field1C;
    gControllerLayout = gDiscBase->layout[0];
    gUseNegcon = gDiscBase->useNegcon[0];
    gMissionField138 = gDiscBase->field138;
    gMissionField150 = gDiscBase->field150;
    gMissionField13C = gDiscBase->field13C;
    gMissionFactorA = gDiscBase->factorA;
    gMissionFactorB = gDiscBase->factorB;
    gMissionField120 = gDiscBase->field120;
    gSelectedWingman = gDiscBase->wingman;
    gMissionSlot = gDiscBase->slot;
    __asm__("" : : : "memory"); /* FAKE(asm): keep the controller settings loads after the mission fields */
    diff = saved->difficulty;
#ifdef REGION_JPN
    __asm__(""); /* FAKE(asm): keep the config loads ordered */
    gDifficulty = diff;
    __asm__(""); /* FAKE(asm): write difficulty before reading saved flags */
    diff = saved->flags;
    __asm__(""); /* FAKE(asm): finish config loads before setting up bindings */
    i = 0;
    use = gUseNegcon;
    gCaptionsDisabled = (diff & 2) >> 1;
#else
    use = gUseNegcon;
    __asm__(""); /* FAKE(asm): read the controller type before the loop setup */
    gDifficulty = diff;
    i = 0;
    gCaptionsDisabled = 1;
#endif
    layout = gControllerLayout;
    dest = gControllerBindings;
    __asm__(""); /* FAKE(asm): delay the config pointer reload */
    p = gDiscBase;
    __asm__(""); /* FAKE(asm): keep the binding index calculation after the reload */
    for (; i < 14; i++) {
        int offset = i << 2;
        val = p->bindings[0][(use << 1) | layout][i];
        __asm__(""); /* FAKE(asm): fill the load delay with the destination calculation */
        *(int *)(offset + (long)dest) = val;
    }
    center = gDiscBase->center[0];
    low = center - gDiscBase->minimum[0];
    low += (unsigned)low >> 31;
    gTwistCenter = center;
    high = gDiscBase->maximum[0];
    __asm__(""); /* FAKE(asm): store the twist center before rounding */
    gTwistLowerRange = low >> 1;
    gTwistUpperRange = (high - center) / 2;
    if (!gTwistLowerRange) gTwistLowerRange = 1;
    if (!gTwistUpperRange) gTwistUpperRange = 1;
    for (i = 0; i < 18; i++) gMissionFlags[i] = gDiscBase->missions[i];
}
