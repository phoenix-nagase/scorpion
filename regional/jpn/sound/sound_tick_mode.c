extern int gSoundTickLocked, gSoundTickMode, gSequenceTickRate;

void setSoundTickMode(int mode) {
    if (mode & 0x1000) {
        gSoundTickLocked = 1;
        gSoundTickMode = mode & 0xfff;
    } else {
        gSoundTickLocked = 0;
        gSoundTickMode = mode;
    }
    if (gSoundTickMode < 4) {
        switch (gSoundTickMode) {
        case 3:
            gSequenceTickRate = 120;
            break;
        case 2:
            gSequenceTickRate = 240;
            break;
        case 1:
            gSequenceTickRate = 60;
            break;
        case 0:
            gSequenceTickRate = 60;
            break;
        default:
            gSequenceTickRate = 60;
            break;
        }
    } else {
        gSequenceTickRate = gSoundTickMode;
    }
}
