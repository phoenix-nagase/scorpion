#include "voice.h"

static inline void stopNoise(unsigned char i) {
    gVoiceChannels[i].active = 0;
    gVoiceChannels[i].level = 0;
    gVoiceRegisters[25].pitch = 0;
    gVoiceRegisters[25].start = 0;
}

unsigned char stopSequenceNote(short sequence, short bank, short program, unsigned short note) {
    unsigned char i, count = 0;

    for (i = 0; i < gVoiceCount; i++) {
        if (gVoiceChannels[i].note == note && gVoiceChannels[i].program == program &&
            gVoiceChannels[i].sequence == sequence && gVoiceChannels[i].bank == bank) {
            if (gVoiceChannels[i].priority == 255) {
                stopNoise(i);
            } else {
                gCurrentVoice = i;
                /* FAKE(asm): reload the selected voice for the key masks. */
                __asm__("" : "=m"(gCurrentVoice) : "m"(gCurrentVoice));
                stopVoice();
            }
            count++;
        }
    }
    return count;
}
