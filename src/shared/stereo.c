extern short gVoiceBankMode;

void enableSoundMono(void) {
    gVoiceBankMode = 1;
    __asm__ volatile("" ::: "memory"); /* FAKE(asm): store the mode before the return */
}

void enableSoundStereo(void) {
    gVoiceBankMode = 0;
    __asm__ volatile("" ::: "memory"); /* FAKE(asm): store the mode before the return */
}
