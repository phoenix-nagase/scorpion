#include "voice.h"

extern short calculateVoicePitch(unsigned short, unsigned short);
extern int selectSoundProgram(short, short);
extern unsigned char gVoiceTone;
extern short gVolumeIndex;

int setVoicePitch(short voice, short bank, short program, short note, short unused, unsigned short key, unsigned short fine) {
    if ((unsigned short)voice < 24) {
        if (gVoiceChannels[voice].bank != bank || gVoiceChannels[voice].program != program) return -1;
        if (gVoiceChannels[voice].note == note) {
            selectSoundProgram(gVoiceChannels[voice].bank, gVoiceChannels[voice].program);
            gVolumeIndex = 32;
            gCurrentVoice = voice;
            gVoiceTone = gVoiceChannels[voice].sample;
            gVoiceShadow[voice].pitch = calculateVoicePitch(key, fine);
            gVoiceDirty[voice] |= 4;
            return 0;
        }
    }
    return -1;
}
