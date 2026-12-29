typedef struct { int bank, cue; } SoundCue;
extern SoundCue gSoundCues[];
extern void playPackedCue(int, int, int, int);

void playSoundCue(int i, int left, int right) {
    register int rhs __asm__("$7"); /* FAKE(asm): preserve the original argument shuffle */
    register int l __asm__("$2") = left;
    register int bank __asm__("$4") = gSoundCues[i].bank;
    register int cue __asm__("$5") = gSoundCues[i].cue;
    rhs = right;
    playPackedCue(bank, cue, l, rhs);
}

void playSoundCueAlt(int i, int left, int right) {
    register int rhs __asm__("$7"); /* FAKE(asm): preserve the original argument shuffle */
    register int l __asm__("$2") = left;
    register int bank __asm__("$4") = gSoundCues[i].bank;
    register int cue __asm__("$5") = gSoundCues[i].cue;
    rhs = right;
    playPackedCue(bank, cue, l, rhs);
}
