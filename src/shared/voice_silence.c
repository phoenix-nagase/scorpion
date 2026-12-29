#include "voice.h"

void silenceSequence(short seq) {
    unsigned char i;
    for (i = 0; i < gVoiceCount; i++) {
        if (gVoiceChannels[i].sequence == seq) {
            unsigned short *index = &gCurrentVoice;
            *index = i;
            stopVoice();
        }
    }
}
