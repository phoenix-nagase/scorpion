#include "voice.h"

void clearActiveVoices(void) {
    short i;
    for (i = 0; i < gVoiceCount; i++) {
        if (gVoiceChannels[i].active == 1) {
            gVoiceChannels[(unsigned char)i].active = 0;
            gVoiceChannels[(unsigned char)i].level = 0;
            gVoiceRegisters[25].pitch = 0;
            gVoiceRegisters[25].start = 0;
        }
    }
}
