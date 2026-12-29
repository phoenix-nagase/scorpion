#ifndef VOICE_H
#define VOICE_H

typedef struct { short left, right, pitch, start; unsigned short adsr1, adsr2, env, repeat; } Voice;
typedef struct {
    short priority, age, level, field6, note, sequence, fieldC, program, sample, bank;
    unsigned char channel, field15, field16, active;
} Channel;
extern Channel gVoiceChannels[];
extern Voice gVoiceShadow[];
extern Voice *gVoiceRegisters;
extern unsigned char gVoiceDirty[], gVoiceCount;
extern unsigned short gCurrentVoice, gKeyOffLow, gKeyOffHigh, gKeyOnLow, gKeyOnHigh;

static inline void stopVoice(void) {
    unsigned short lo, hi;
    unsigned short n = gCurrentVoice;
    if (n < 16) {
        lo = 1 << n;
        hi = 0;
    } else {
        lo = 0;
        hi = 1 << (n - 16);
    }
    gVoiceChannels[n].active = 0;
    gVoiceChannels[n].level = 0;
    gVoiceChannels[n].priority = 0;
    gKeyOffLow |= lo;
    gKeyOffHigh |= hi;
    gKeyOnLow &= ~gKeyOffLow;
    gKeyOnHigh &= ~gKeyOffHigh;
}

#endif
