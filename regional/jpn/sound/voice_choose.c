typedef struct {
    short priority, age, level;
    unsigned short envelope;
    short note, sequence, fieldC, program, sample, bank, rank;
    unsigned char field16, active;
} VoiceSlot;

extern VoiceSlot gVoiceChannels[];
extern unsigned char gVoiceCount;

extern unsigned char gVoiceRequestPriority;

int chooseVoice(int unused) {
    unsigned short idleRank = 65535;
    unsigned short activeRank = 65535;
    unsigned short idleLevel = 65535;
    unsigned short activeLevel = 65535;
    unsigned char idle = 99;
    /* FAKE(asm): preserve the active candidate register across both scans. */
    register unsigned char active __asm__("$9") = 99;
    unsigned char i;
    for (i = 0; i < gVoiceCount; i++) {
        if (!gVoiceChannels[i].active && !gVoiceChannels[i].envelope) return i;
    }
    for (i = 0; i < gVoiceCount; i++) {
        if (!gVoiceChannels[i].active) {
            if (gVoiceChannels[i].rank < idleRank) {
                idleRank = gVoiceChannels[i].rank;
                idleLevel = gVoiceChannels[i].envelope;
                idle = i;
            } else if (gVoiceChannels[i].rank == idleRank && gVoiceChannels[i].envelope < idleLevel) {
                idleLevel = gVoiceChannels[i].envelope;
                idle = i;
            }
        } else if (idle == 99 && gVoiceChannels[i].rank <= gVoiceRequestPriority) {
            if (gVoiceChannels[i].rank < activeRank) {
                activeRank = gVoiceChannels[i].rank;
                activeLevel = gVoiceChannels[i].envelope;
                active = i;
            } else if (gVoiceChannels[i].rank == activeRank && gVoiceChannels[i].envelope < activeLevel) {
                activeLevel = gVoiceChannels[i].envelope;
                active = i;
            }
        }
        gVoiceChannels[i].age++;
        /* FAKE(asm): reload the global voice state at this boundary. */
        __asm__("" ::: "memory");
    }
    if (idle != 99) return idle;
    if (active != 99) return active;
    return gVoiceCount;
}
