#include "sequence.h"

extern short gSequenceCount, gTrackCount;

void setSequenceTable(SoundTrack *table, short sequences, short tracks) {
    int i, j;
    gSequenceCount = sequences;
    gTrackCount = tracks;
    for (i = 0; i < sequences; i++) {
        gSoundTracks[i] = &table[i * tracks];
    }
    for (i = 0; i < gSequenceCount; i++) {
        for (j = 0; j < gTrackCount; j++) {
            gSoundTracks[i][j].flags = 0;
            *(unsigned char *)&gSoundTracks[i][j].reserved0 = 255;
            gSoundTracks[i][j].fadeAmount = 0;
            gSoundTracks[i][j].fadeValue = 0;
            gSoundTracks[i][j].field94 = 0;
            gSoundTracks[i][j].fadeTicks = 0;
            gSoundTracks[i][j].fadeStep = 0;
            gSoundTracks[i][j].targetTempo = 0;
            gSoundTracks[i][j].tempoTicks = 0;
            gSoundTracks[i][j].field9C = 0;
            gSoundTracks[i][j].tempoStep = 0;
            gSoundTracks[i][j].field72 = 127;
            gSoundTracks[i][j].field74 = 127;
        }
    }
}
