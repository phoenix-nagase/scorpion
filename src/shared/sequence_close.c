#include "sequence.h"

extern void setTrackVolume(short, unsigned short, unsigned short, short);
extern void silenceSequence(short);
extern unsigned gSequenceMask;
extern short gTrackCount;

void closeSequence(short seq) {
    int i;
    setTrackVolume(seq, 0, 0, 1);
    silenceSequence(seq);
    gSequenceMask &= ~(1 << seq);
    for (i = 0; i < gTrackCount; i++) {
        gSoundTracks[seq][i].flags = 0;
        *(unsigned char *)&gSoundTracks[seq][i].reserved0 = 255;
        gSoundTracks[seq][i].fadeAmount = 0;
        gSoundTracks[seq][i].fadeValue = 0;
        gSoundTracks[seq][i].field94 = 0;
        gSoundTracks[seq][i].fadeTicks = 0;
        gSoundTracks[seq][i].fadeStep = 0;
        gSoundTracks[seq][i].targetTempo = 0;
        gSoundTracks[seq][i].tempoTicks = 0;
        gSoundTracks[seq][i].field9C = 0;
        gSoundTracks[seq][i].tempoStep = 0;
        gSoundTracks[seq][i].field72 = 127;
        gSoundTracks[seq][i].field74 = 127;
    }
}

void closeSequenceSet(short seq) {
    int i;
    setTrackVolume(seq, 0, 0, 1);
    silenceSequence(seq);
    gSequenceMask &= ~(1 << seq);
    for (i = 0; i < gTrackCount; i++) {
        gSoundTracks[seq][i].flags = 0;
        *(unsigned char *)&gSoundTracks[seq][i].reserved0 = 255;
        gSoundTracks[seq][i].fadeAmount = 0;
        gSoundTracks[seq][i].fadeValue = 0;
        gSoundTracks[seq][i].field94 = 0;
        gSoundTracks[seq][i].fadeTicks = 0;
        gSoundTracks[seq][i].fadeStep = 0;
        gSoundTracks[seq][i].targetTempo = 0;
        gSoundTracks[seq][i].tempoTicks = 0;
        gSoundTracks[seq][i].field9C = 0;
        gSoundTracks[seq][i].tempoStep = 0;
        gSoundTracks[seq][i].field72 = 127;
        gSoundTracks[seq][i].field74 = 127;
    }
}
