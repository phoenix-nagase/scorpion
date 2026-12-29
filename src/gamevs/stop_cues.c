typedef struct { int bank, cue; } SoundCue;
extern SoundCue gSoundCues[];
extern void stopPackedCue(int, int);

void stopSoundCue(int i) {
    stopPackedCue(gSoundCues[i].bank, gSoundCues[i].cue);
}

void stopSoundCues(void) {
    int i;
    for (i = 0; i < 25; i++) {
        stopPackedCue(gSoundCues[i].bank, gSoundCues[i].cue);
    }
}
