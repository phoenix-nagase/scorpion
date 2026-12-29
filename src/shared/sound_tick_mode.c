extern int gSoundTickLocked, gSoundTickMode, gSequenceTickRate, gSoundVideoMode;

void setSoundTickMode(int mode) {
    if (mode & 0x1000) {
        gSoundTickLocked = 1;
        gSoundTickMode = mode & 0xfff;
    } else {
        gSoundTickLocked = 0;
        gSoundTickMode = mode;
    }
    if (gSoundTickMode < 6) {
        switch (gSoundTickMode) {
        case 4:
            gSequenceTickRate = 50;
            if (gSoundVideoMode == 1) gSoundTickMode = 5;
            else gSoundTickMode = 50;
            break;
        case 1:
            gSequenceTickRate = 60;
            if (gSoundVideoMode == 0) gSoundTickMode = 5;
            else gSoundTickMode = 60;
            break;
        case 3:
            gSequenceTickRate = 120;
            break;
        case 2:
            gSequenceTickRate = 240;
            break;
        case 5:
            switch (gSoundVideoMode) {
            case 0: gSequenceTickRate = 60; break;
            case 1: gSequenceTickRate = 50; break;
            default: gSequenceTickRate = 60; break;
            }
            break;
        case 0:
            switch (gSoundVideoMode) {
            case 0: gSequenceTickRate = 60; break;
            case 1: gSequenceTickRate = 50; break;
            default: gSequenceTickRate = 60; break;
            }
            break;
        default:
            gSequenceTickRate = 60;
            break;
        }
    } else {
        gSequenceTickRate = gSoundTickMode;
    }
}
