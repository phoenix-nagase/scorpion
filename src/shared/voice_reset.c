#include "voice.h"

void resetVoices(void) {
    short i;
    for (i = 0; i < gVoiceCount; i++) {
        Voice *v;
        gVoiceChannels[i].age = 24;
        gVoiceChannels[i].priority = 255;
        gVoiceChannels[i].active = 0;
        gVoiceChannels[i].level = 0;
        gVoiceChannels[i].field6 = 0;
        gVoiceChannels[i].sequence = 255;
        gVoiceChannels[i].fieldC = 0;
        gVoiceChannels[i].program = 0;
        gVoiceChannels[i].sample = 255;
        v = (Voice *)((short *)gVoiceRegisters + (short)(i * 8));
        v->start = 0x200;
        v->pitch = 0x1000;
        v->adsr1 = 0x80FF;
        v->left = 0;
        v->right = 0;
        v->adsr2 = 0x4000;
        __asm__(""); /* FAKE(asm): finish register writes before selecting the voice */
        gCurrentVoice = i;
        __asm__("" : : : "memory"); /* FAKE(asm): reload the selected voice */
        stopVoice();
    }
}
