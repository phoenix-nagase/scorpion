typedef struct { short left, right, pitch, start; unsigned short adsr1, adsr2, env, repeat; } Voice;
typedef struct {
    short priority, age, level;
    unsigned short field6;
    short note, sequence, fieldC, program, sample, bank;
    unsigned char channel, field15, field16, active;
} FlushChannel;
extern FlushChannel gVoiceChannels[];
extern Voice gVoiceShadow[];
extern Voice *gVoiceRegisters;
extern unsigned char gVoiceDirty[], gVoiceCount;
extern unsigned short gCurrentVoice, gKeyOffLow, gKeyOffHigh, gKeyOnLow, gKeyOnHigh;

extern int gVoiceHistoryIndex;
extern unsigned gVoiceHistory[];
extern unsigned char gVoiceKeepActive;
extern unsigned short gVoiceReverbLow, gVoiceReverbHigh;

void flushSoundVoices(void) {
    int i;
    int j;
    unsigned char *dirty;
    short *left, *right;
    unsigned short *a1, *a2;
    unsigned mask;
    gVoiceHistoryIndex = (gVoiceHistoryIndex + 1) & 15;
    gVoiceHistory[gVoiceHistoryIndex] = 0;
    for (i = 0; i < gVoiceCount; i++) {
        gVoiceChannels[i].field6 = gVoiceRegisters[i].env;
        /* FAKE(asm): keep the envelope reload and loop counter allocation. */
        __asm__("" : "=m"(gVoiceChannels[i].field6) : "m"(gVoiceChannels[i].field6));
        /* FAKE(asm): keep the envelope reload and loop counter allocation. */
        __asm__("" : : "r"(i));
        /* FAKE(asm): keep the envelope reload and loop counter allocation. */
        __asm__("" : : "r"(i));
        if (!(unsigned short)gVoiceChannels[i].field6) gVoiceHistory[gVoiceHistoryIndex] |= 1 << i;
    }
    if (!gVoiceKeepActive) {
        mask = -1;
        for (i = 0; i < 15; i++) mask &= gVoiceHistory[i];
        for (i = 0; i < gVoiceCount; i++) {
            if (mask & (1 << i)) gVoiceChannels[i].active = 0;
        }
    }
    left = &gVoiceShadow->left;
    right = &gVoiceShadow->right;
    a1 = &gVoiceShadow->adsr1;
    a2 = &gVoiceShadow->adsr2;
    gKeyOnLow &= ~gKeyOffLow;
    gKeyOnHigh &= ~gKeyOffHigh;
    j = 0;
    dirty = gVoiceDirty;
    do {
        if ((*dirty) & 1) {
            gVoiceRegisters[j].left = left[j * 8];
            gVoiceRegisters[j].right = right[j * 8];
        }
        if ((*dirty) & 4) gVoiceRegisters[j].pitch = gVoiceShadow[j].pitch;
        if ((*dirty) & 8) gVoiceRegisters[j].start = gVoiceShadow[j].start;
        if ((*dirty) & 16) {
            gVoiceRegisters[j].adsr1 = a1[j * 8];
            gVoiceRegisters[j].adsr2 = a2[j * 8];
        }
        (*dirty) = 0;
        dirty++;
        j++;
    } while ((int)dirty < (int)gVoiceChannels);
    ((short *)gVoiceRegisters)[198] = gKeyOffLow;
    ((short *)gVoiceRegisters)[199] = gKeyOffHigh;
    ((short *)gVoiceRegisters)[196] = gKeyOnLow;
    ((short *)gVoiceRegisters)[197] = gKeyOnHigh;
    ((short *)gVoiceRegisters)[204] = gVoiceReverbLow;
    ((short *)gVoiceRegisters)[205] = gVoiceReverbHigh;
    gKeyOffLow = 0; gKeyOffHigh = 0; gKeyOnLow = 0; gKeyOnHigh = 0;
}
