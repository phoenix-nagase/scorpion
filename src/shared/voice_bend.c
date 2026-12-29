#include "voice.h"
#include "sequence.h"

extern unsigned char gProgramIndex, gVoiceTone;
extern SequenceTone *gSoundTones;
extern unsigned short calculateVoicePitch(unsigned short, unsigned short);

void bendVoice(unsigned char voice, short bend) {
    int offset = voice * 8;
    int index, amount;
    unsigned short note, fine;
    if (voice < 24) {
        unsigned char *program = &gProgramIndex;
        *program = gVoiceChannels[voice].fieldC;
        gVoiceTone = gVoiceChannels[voice].sample;
        gCurrentVoice = voice;
        index = gVoiceTone + *program * 16;
        if (bend >= 0) {
            amount = bend * gSoundTones[index].bendMax;
            note = gVoiceChannels[voice].note + amount / 127;
            fine = amount % 127;
        } else {
            int amount = bend * gSoundTones[index].bendMin;
            note = gVoiceChannels[voice].note + amount / 127 - 1;
            fine = amount / 127 + 127;
        }
        ((short *)gVoiceShadow)[offset + 2] = calculateVoicePitch(note, fine);
        gVoiceDirty[voice] |= 4;
    }
}
