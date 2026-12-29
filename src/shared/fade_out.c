#include "sequence.h"

extern void setTrackVolume(short, unsigned short, unsigned short, short);
extern int readSequenceVolume(short, unsigned short *, unsigned short *);

void updateTrackFadeOut(short seq, short track) {
    SoundTrack *t = &gSoundTracks[seq][track];
    unsigned short left, right;
    t->fadeTicks--;
    if (t->fadeStep > 0) {
        /* FAKE(goto): skip the fade calculation but still refresh both levels. */
        if (t->fadeTicks % t->fadeStep) goto refresh;
        if (t->fadeAmount > 0) {
            t->fadeValue -= 1;
            if (t->fadeValue >= 0) {
                readSequenceVolume(seq, &left, &right);
                if (left && right) {
                    setTrackVolume(seq, left - 1, right - 1, 0);
                } else {
                    setTrackVolume(seq, 0, 0, 0);
                    gSoundTracks[seq][track].flags &= ~32;
                }
            } else {
                setTrackVolume(seq, 0, 0, 0);
                gSoundTracks[seq][track].flags &= ~32;
            }
        } else if (t->fadeAmount < 0) {
            t->fadeValue += 1;
            if (t->fadeValue <= 0) {
                readSequenceVolume(seq, &left, &right);
                if (left + 1 <= 127 && right + 1 <= 127) {
                    setTrackVolume(seq, left + 1, right + 1, 0);
                } else {
                    setTrackVolume(seq, 127, 127, 0);
                    gSoundTracks[seq][track].flags &= ~32;
                }
            } else {
                setTrackVolume(seq, 127, 127, 0);
                gSoundTracks[seq][track].flags &= ~32;
            }
        }
    } else {
        if (t->fadeAmount > 0) {
            t->fadeValue += t->fadeStep;
            if (t->fadeValue >= 0) {
                readSequenceVolume(seq, &left, &right);
                if (left >= -t->fadeStep && right >= -t->fadeStep) {
                    setTrackVolume(seq, left + t->fadeStep, right + t->fadeStep, 0);
                } else {
                    setTrackVolume(seq, 0, 0, 0);
                    gSoundTracks[seq][track].flags &= ~32;
                }
            } else {
                setTrackVolume(seq, 0, 0, 0);
                gSoundTracks[seq][track].flags &= ~32;
            }
        } else if (t->fadeAmount < 0) {
            t->fadeValue -= t->fadeStep;
            if (t->fadeValue <= 0) {
                readSequenceVolume(seq, &left, &right);
                if (left - t->fadeStep <= 127 && right - t->fadeStep <= 127) {
                    setTrackVolume(seq, left - t->fadeStep, right - t->fadeStep, 0);
                } else {
                    setTrackVolume(seq, 127, 127, 0);
                    gSoundTracks[seq][track].flags &= ~32;
                }
            } else {
                setTrackVolume(seq, 127, 127, 0);
                gSoundTracks[seq][track].flags &= ~32;
            }
        }
    }
    if (!t->fadeTicks || !t->fadeValue) {
        gSoundTracks[seq][track].flags &= ~32;
    }
refresh:
    readSequenceVolume(seq, (unsigned short *)&t->left, (unsigned short *)&t->right);
}
