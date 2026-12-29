#include "voice.h"

extern unsigned char gVoiceRequestPriority;
extern int chooseVoice(int);

void startNoiseVoice(short left, short right) {
    unsigned char i;
    int selected;
    unsigned short low, high;
    short scratch[2]; /* FAKE(pad): preserve the call frame. */
    gVoiceRequestPriority = 127;
    selected = (unsigned char)chooseVoice(255);
    gCurrentVoice = selected;
    if (selected < gVoiceCount) {
        i = *(unsigned char *)&gCurrentVoice;
        gVoiceShadow[i].right = right;
        gVoiceShadow[i].left = left;
        gVoiceDirty[i] |= 3;
        if (i < 16) {
            low = 1 << i;
            high = 0;
        } else {
            low = 0;
            high = 1 << (i - 16);
        }
        gVoiceChannels[i].level = 10;
        gVoiceChannels[i].active = 1;
        gVoiceChannels[i].age = 0;
        gKeyOnLow |= low;
        gKeyOnHigh |= high;
        gKeyOffLow &= ~gKeyOnLow;
        gKeyOffHigh &= ~gKeyOnHigh;
        ((short *)gVoiceRegisters)[202] = low;
        ((short *)gVoiceRegisters)[203] = high;
    }
}
