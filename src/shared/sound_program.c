typedef struct {
    unsigned char tones;
    unsigned char volume;
    unsigned char priority;
    unsigned char mode;
    unsigned char pan;
    unsigned char reserved[11];
} SoundProgram;

extern SoundProgram *gSoundPrograms;
extern int selectSoundProgram(short bank, short program);

int SsUtSetProgVol(short bank, short program, unsigned char volume) {
    if (selectSoundProgram(bank, program)) return -1;
    gSoundPrograms[program].volume = volume;
    return gSoundPrograms[program].volume;
}

int SsUtGetProgVol(short bank, short program) {
    if (selectSoundProgram(bank, program)) return -1;
    return gSoundPrograms[program].volume;
}

int SsUtSetProgPan(short bank, short program, unsigned char pan) {
    if (selectSoundProgram(bank, program)) return -1;
    gSoundPrograms[program].pan = pan;
    return gSoundPrograms[program].pan;
}

int SsUtGetProgPan(short bank, short program) {
    if (selectSoundProgram(bank, program)) return -1;
    return gSoundPrograms[program].pan;
}
