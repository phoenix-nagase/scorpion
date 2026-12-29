#include "voice.h"

extern int gSequenceBusy;

int stopSoundVoice(unsigned short voice) {
    if (gSequenceBusy == 1) return -1;
    gSequenceBusy = 1;
    if (voice < 24) {
        gCurrentVoice = voice;
        /* FAKE(asm): reload the selected voice before computing masks. */
        __asm__("" : : : "memory");
        stopVoice();
        gSequenceBusy = 0;
        return 0;
    }
    gSequenceBusy = 0;
    return -1;
}
