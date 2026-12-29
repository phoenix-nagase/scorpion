#include "voice_request.h"
#include "sequence.h"

typedef struct {
    short priority, age, level, field6, note, sequence, fieldC, program, sample, bank, rank;
    unsigned char field16, active;
} NoteChannel;
extern NoteChannel gVoiceChannels[];
extern short gCurrentVoice;
extern unsigned char gVoiceCount;
extern int selectSoundProgram(short, short), chooseVoice(short);
extern unsigned short currentVoicePitch(void);
extern void keySampleVoice(int, unsigned short), keyNoiseVoice(unsigned char), loadVoiceSample(void);
extern unsigned char stopSequenceNote(short, short, short, unsigned short);
extern SequenceTone *gSoundTones;
extern SoundProgram *gSoundPrograms;
extern unsigned short *gSelectedHeader;

static inline unsigned char collectTones(unsigned char *tones, unsigned char *samples) {
    SequenceTone *t;
    unsigned char count = 0, i;

    for (i = 0; i < gVoiceRequest.tones; i++) {
        t = &gSoundTones[gVoiceRequest.index * 16 + i];
        if (t->minNote <= gVoiceRequest.key && gVoiceRequest.key <= t->maxNote) {
            samples[count] = t->sample;
            tones[count++] = i;
        }
    }
    return count;
}

int startSequenceNote(short sequence, short bank, short program, short key, unsigned short volume, unsigned short pan) {
    unsigned char samples[128], tones[128];
    unsigned char i, count;
    SequenceTone *t;
    SoundProgram *p;
    int voices;
    if (selectSoundProgram(bank, program)) return -1;
    gVoiceRequest.seq = sequence & 255;
    gVoiceRequest.key = key;
    gVoiceRequest.fine = 0;
    gVoiceRequest.volume = volume;
    gVoiceRequest.pan = pan;
    p = &gSoundPrograms[program];
    gVoiceRequest.programVolume = p->volume;
    gVoiceRequest.programPan = p->pan;
    gVoiceRequest.tones = p->tones;
    voices = 0;
    if (gVoiceRequest.index >= gSelectedHeader[9]) return -1;
    if (!volume) {
        stopSequenceNote(sequence, bank, program, key);
        /* FAKE(goto): share the result with the tone loop. */
        goto done;
    }
    count = collectTones(tones, samples);
    for (i = 0; i < count; i++) {
        gVoiceRequest.sample = samples[i];
        gVoiceRequest.tone = tones[i];
        t = &gSoundTones[gVoiceRequest.tone + gVoiceRequest.index * 16];
        gVoiceRequest.priority = t->priority;
        gVoiceRequest.toneVolume = t->volume;
        gVoiceRequest.tonePan = t->pan;
        gVoiceRequest.center = t->center;
        gVoiceRequest.shift = t->shift;
        gVoiceRequest.mode = t->mode;
        gVoiceRequest.minNote = t->minNote;
        gVoiceRequest.maxNote = t->maxNote;
        gVoiceRequest.voice = (unsigned char)chooseVoice(0);
        if (gVoiceRequest.voice < gVoiceCount) {
            gVoiceChannels[gVoiceRequest.voice].active = 1;
            gVoiceChannels[gVoiceRequest.voice].age = 0;
            gVoiceChannels[gVoiceRequest.voice].sequence = sequence;
            gVoiceChannels[gVoiceRequest.voice].bank = gVoiceRequest.bank;
            gVoiceChannels[gVoiceRequest.voice].fieldC = gVoiceRequest.index;
            gVoiceChannels[gVoiceRequest.voice].program = program;
            gVoiceChannels[gVoiceRequest.voice].sample = gVoiceRequest.tone;
            gVoiceChannels[gVoiceRequest.voice].note = key;
            gVoiceChannels[gVoiceRequest.voice].rank = gVoiceRequest.priority;
            gVoiceChannels[gVoiceRequest.voice].priority = gVoiceRequest.sample;
            loadVoiceSample();
            if (gVoiceRequest.sample == 255) keyNoiseVoice(gVoiceRequest.voice);
            else keySampleVoice(count, currentVoicePitch());
            voices = (voices << 4) | gCurrentVoice;
        }
    }
done:
    return voices;
}
