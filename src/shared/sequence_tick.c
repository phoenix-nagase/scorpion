#include "sequence.h"

extern int gSequenceBusy;
extern unsigned int gSequenceMask;
extern short gSequenceCount, gTrackCount;
extern void flushSoundVoices(void);
extern void tickTrack(short, short), pauseTrack(short, short), resumeTrack(short, short), rewindTrack(short, short);
extern void updateTrackFadeIn(short, short), updateTrackFadeOut(short, short), adjustTrackTempo(short, short);

void advanceSequences(void) {
    int i, j;
    if (gSequenceBusy == 1) return;
    gSequenceBusy = 1;
    flushSoundVoices();
    for (i = 0; i < gSequenceCount; i++) {
        unsigned mask = 1u << i;
        if (mask & gSequenceMask) {
            for (j = 0; j < gTrackCount; j++) {
                if (gSoundTracks[i][j].flags & 1) {
                    tickTrack(i, j);
                    if (gSoundTracks[i][j].flags & 16) updateTrackFadeIn(i, j);
                    if (gSoundTracks[i][j].flags & 32) updateTrackFadeOut(i, j);
                    if (gSoundTracks[i][j].flags & 64) adjustTrackTempo(i, j);
                    if (gSoundTracks[i][j].flags & 128) adjustTrackTempo(i, j);
                }
                if (gSoundTracks[i][j].flags & 2) pauseTrack(i, j);
                if (gSoundTracks[i][j].flags & 8) resumeTrack(i, j);
                if (gSoundTracks[i][j].flags & 4) {
                    rewindTrack(i, j);
                    gSoundTracks[i][j].flags = 0;
                }
            }
        }
    }
    gSequenceBusy = 0;
}
