#include "sequence.h"

/* PROTO: the dispatcher passes the event byte as a word, including to pitch bend which ignores it. */
extern void handleSequenceNote(short, short, int, unsigned char);
extern void handleSequenceControl(short, short, int);
extern void changeSequenceProgram(short, short, int);
extern void handlePitchBend(short, short, int);
extern void handleSequenceMeta(short, short, int);

void processTrackEvent(short seq, short track) {
    unsigned char velocity;
    /* FAKE(asm): keep the first event byte in a saved register across delta reads. */
    register unsigned int value __asm__("$16");
    SoundTrack *t = &gSoundTracks[seq][track];
    value = *t->cursor++;

    if (value & 0x80) {
        unsigned char chan = value & 15;
        /* FAKE(asm): reuse the third argument register for the status. */
        register int op __asm__("$6") = value & 0xf0;
        t->channel = chan;
        switch (op) {
        case 0x90:
            t->field11 = 0x90;
            value = *t->cursor++;
            velocity = *t->cursor++;
            t->delta = readSequenceDelta(seq, track);
            handleSequenceNote(seq, track, value, velocity);
            break;
        case 0xb0:
            t->field11 = 0xb0;
            handleSequenceControl(seq, track, *t->cursor++);
            break;
        case 0xc0:
            t->field11 = 0xc0;
            changeSequenceProgram(seq, track, *t->cursor++);
            break;
        case 0xe0:
            t->field11 = 0xe0;
            handlePitchBend(seq, track, *t->cursor++);
            break;
        case 0xf0:
            t->field11 = 0xff;
            t->channel = chan;
            handleSequenceMeta(seq, track, *t->cursor++);
            break;
        }
    } else {
        switch (t->field11) {
        case 0x90:
            velocity = *t->cursor++;
            t->delta = readSequenceDelta(seq, track);
            handleSequenceNote(seq, track, value, velocity);
            break;
        case 0xb0:
            handleSequenceControl(seq, track, value);
            break;
        case 0xc0:
            changeSequenceProgram(seq, track, value);
            break;
        case 0xe0:
            handlePitchBend(seq, track, value);
            break;
        case 0xff:
            handleSequenceMeta(seq, track, value);
            break;
        }
    }
}
