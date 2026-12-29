#include "voice_request.h"
#include "voice.h"
#include "sequence.h"

extern unsigned short gSequenceState;
extern unsigned gVoiceHistory[];
extern unsigned short (*gSoundPrograms)[8];
extern SequenceTone *gSoundTones;

void loadVoiceSample(void) {
    int i;

    gVoiceRequest.offset = (short)gVoiceRequest.voice * 8;
    gVoiceRequest.toneIndex = gVoiceRequest.tone + gVoiceRequest.index * 16;
    gVoiceChannels[(short)gVoiceRequest.voice].field6 = 32767;
    for (i = 0; i < 16; i++) gVoiceHistory[i] &= ~(1 << gVoiceRequest.voice);
    if ((gVoiceRequest.sample & 1) > 0)
        ((unsigned short *)gVoiceShadow)[gVoiceRequest.offset + 3] = gSoundPrograms[((short)gVoiceRequest.sample - 1) / 2][6];
    else
        ((unsigned short *)gVoiceShadow)[gVoiceRequest.offset + 3] = gSoundPrograms[((short)gVoiceRequest.sample - 1) / 2][7];
    gVoiceDirty[(short)gCurrentVoice] |= 8;
    /* FAKE(asm): finish the start address before loading ADSR. */
    __asm__ volatile("# ADSR");
    ((unsigned short *)gVoiceShadow)[gVoiceRequest.offset + 4] = gSoundTones[gVoiceRequest.index * 16 + gVoiceRequest.tone].adsr1;
    ((unsigned short *)gVoiceShadow)[gVoiceRequest.offset + 5] = gSoundTones[gVoiceRequest.index * 16 + gVoiceRequest.tone].adsr2 + gSequenceState;
    gVoiceDirty[(short)gVoiceRequest.voice] |= 48;
}
