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
    unsigned char selected = 99;
    unsigned short level = 65535;
    unsigned char matches = 0;
    unsigned short age = 0;
    unsigned char candidate = 99;
    unsigned short priority = gVoiceRequestPriority;
    unsigned char i;
    for (i = 0; i < gVoiceCount; i++) {
        if (!gVoiceChannels[i].active && !gVoiceChannels[i].envelope) {
            selected = i;
            break;
        }
        if (gVoiceChannels[i].rank < priority) {
            priority = gVoiceChannels[i].rank;
            candidate = i;
            level = gVoiceChannels[i].envelope;
            age = gVoiceChannels[i].age;
            matches = 1;
        } else if (gVoiceChannels[i].rank == priority) {
            matches++;
            if (gVoiceChannels[i].envelope < level) {
                age = gVoiceChannels[i].age;
                level = gVoiceChannels[i].envelope;
                candidate = i;
            } else if (gVoiceChannels[i].envelope == level &&
                       gVoiceChannels[i].age > age) {
                age = gVoiceChannels[i].age;
                candidate = i;
            }
        }
        /* FAKE(asm): reload the global voice state at this boundary. */
        __asm__("" ::: "memory");
    }
    if (selected == 99) {
        selected = candidate;
        if (!matches) selected = gVoiceCount;
    }
    if (selected < gVoiceCount) {
        for (i = 0; i < gVoiceCount; i++) gVoiceChannels[i].age++;
        gVoiceChannels[selected].age = 0;
        /* FAKE(asm): reload the global voice state at this boundary. */
        __asm__("" ::: "memory");
        gVoiceChannels[selected].rank = gVoiceRequestPriority;
    }
    return selected;
}
