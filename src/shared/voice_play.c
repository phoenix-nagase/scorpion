#include "voice_request.h"
#include "voice.h"
#include "sequence.h"

extern int selectSoundProgram(short, short), chooseVoice(short), gSequenceBusy;
extern unsigned short calculateVoicePitch(unsigned short, unsigned short);
extern void keySampleVoice(int, unsigned short), keyNoiseVoice(unsigned char), loadVoiceSample(unsigned char);
extern SequenceTone *gSoundTones;
extern SoundProgram *gSoundPrograms;

int playProgramVoice(short bank, short program, short tone, short key, unsigned short fine, short left, short right) {
    short i;
    /* FAKE(asm): preserve temporary register allocation. */
    register unsigned char sample __asm__("$4");
    unsigned char index;
    SequenceTone *t;
    SoundProgram *p;
    if (gSequenceBusy == 1) return -1;
    gSequenceBusy = 1;
    if (selectSoundProgram(bank, program) == 0) {
        gVoiceRequest.seq = 32;
        gVoiceRequest.key = key;
        gVoiceRequest.fine = fine;
        gVoiceRequest.tone = tone;
        if (left == right) {
            gVoiceRequest.pan = 64;
            gVoiceRequest.volume = left;
        } else if (left > right) {
            gVoiceRequest.volume = left;
            gVoiceRequest.pan = (right << 6) / left;
        } else {
            gVoiceRequest.volume = right;
            gVoiceRequest.pan = 127 - (left << 6) / right;
        }
        p = &gSoundPrograms[program];
        gVoiceRequest.programVolume = p->volume;
        gVoiceRequest.programPan = p->pan;
        gVoiceRequest.tones = p->tones;
        t = &gSoundTones[gVoiceRequest.tone + gVoiceRequest.index * 16];
        gVoiceRequest.priority = t->priority;
        gVoiceRequest.sample = t->sample;
        gVoiceRequest.toneVolume = t->volume;
        gVoiceRequest.tonePan = t->pan;
        gVoiceRequest.center = t->center;
        gVoiceRequest.shift = t->shift;
        gVoiceRequest.mode = t->mode;
        gVoiceRequest.minNote = t->minNote;
        gVoiceRequest.maxNote = t->maxNote;
        /* FAKE(goto): keep the failure exit before channel setup. */
        if (!gVoiceRequest.sample) goto fail;
        i = (unsigned char)chooseVoice(gVoiceRequest.sample);
        /* FAKE(goto): keep the failure exit before channel setup. */
        if (i == gVoiceCount) goto fail;
        /* FAKE(goto): keep the failure exit before channel setup. */
        goto ready;
    }
fail:
    gSequenceBusy = 0;
    return -1;
ready:
    gVoiceRequest.voice = i;
    gVoiceChannels[i].sequence = 32;
    gVoiceChannels[i].bank = bank;
    index = gVoiceRequest.index;
    gVoiceChannels[i].program = program;
    gVoiceChannels[i].fieldC = index;
    gVoiceChannels[i].priority = gVoiceRequest.sample;
    /* FAKE(asm): commit the priority before reading the tone. */
    __asm__ volatile("# channel");
    sample = gVoiceRequest.tone;
    gVoiceChannels[i].note = key;
    gVoiceChannels[i].active = 1;
    gVoiceChannels[i].age = 0;
    gVoiceChannels[i].sample = sample;
    loadVoiceSample(sample);
    if (gVoiceRequest.sample == 255) keyNoiseVoice(i);
    else keySampleVoice(1, calculateVoicePitch(key, fine));
    gSequenceBusy = 0;
    return i;
}
