#include "voice.h"

static inline void stopNoise(unsigned char i) {
    gVoiceChannels[i].active = 0;
    gVoiceChannels[i].level = 0;
    gVoiceRegisters[25].pitch = 0;
    gVoiceRegisters[25].start = 0;
}

extern int gSequenceBusy;

int stopProgramVoice(short i, short bank, short program, short tone, short note) {
    if (gSequenceBusy == 1) return -1;
    gSequenceBusy = 1;
    if ((unsigned short)i < 24 && gVoiceChannels[i].bank == bank &&
        gVoiceChannels[i].program == program && gVoiceChannels[i].sample == tone && gVoiceChannels[i].note == note) {
        if (gVoiceChannels[i].priority == 255) {
            stopNoise(i);
        } else {
            gCurrentVoice = i;
            /* FAKE(asm): reload the selected voice for the key masks. */
            __asm__("" : "=m"(gCurrentVoice) : "m"(gCurrentVoice));
            stopVoice();
        }
        gSequenceBusy = 0;
        return 0;
    }
    gSequenceBusy = 0;
    return -1;
}
