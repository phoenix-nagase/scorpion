extern int gCueDisabled, gViewMode;
extern int updateSoundCue(int);

void updateViewSound(int id) {
    if (!gCueDisabled && gViewMode < 2) {
        updateSoundCue(id);
    }
}

void updateFlightSound(int id) {
    if (!gCueDisabled) {
        updateSoundCue(id);
    }
}
