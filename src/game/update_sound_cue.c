#include "types.h"

extern short gCuePriorities[], gCueSounds[], gCueDurations[];
extern int gCurrentCue, gCaptionsDisabled, gCueState, gCueTimer;
extern void stopSoundCue(int), playSoundCueAlt(int, int, int), loadCueText(int);

int updateSoundCue(int index) {
    volatile int pad[2]; /* FAKE(pad): retain the original frame */
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int offset __asm__("$16");
    register int cue __asm__("$17");

    value = gCurrentCue;
    __asm__("" : : "r"(value) : "$16", "$17", "$31"); /* FAKE(asm): preserve load and argument order */
    cue = index;
    if (value) {
        a = (int)gCuePriorities;
        __asm__("" : "=r"(a) : "0"(a) : "memory"); /* FAKE(asm): reload object fields */
        value = cue << 1;
        temp = gCurrentCue;
        __asm__("" : "=r"(value), "=r"(temp) : "0"(value), "1"(temp)); /* FAKE(asm): preserve load and argument order */
        value = *(short *)(value + a);
        __asm__("" : "=r"(value), "=r"(temp) : "0"(value), "1"(temp)); /* FAKE(asm): preserve load and argument order */
        temp = *(short *)((temp << 1) + a);
        if (value >= temp) return 0;
        value = gCurrentCue;
        a = gCueSounds[value];
        offset = cue << 1;
        stopSoundCue(a);
    }
    offset = cue << 1;
    a = *(short *)((int)gCueSounds + offset);
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    playSoundCueAlt(a, 127, 127);
    gCueTimer = *(short *)((int)gCueDurations + offset);
    value = gCaptionsDisabled;
    gCurrentCue = cue;
    if (value) return 1;
    gCueState = cue;
    loadCueText(cue - 1);
    return 1;
}
