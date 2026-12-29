#include "sequence.h"

extern void setVibratoWidth(short, short, unsigned char);
extern void setPortamentoTime(short, short, unsigned char);
extern void applySequenceParameter(short, short, unsigned char);
extern short SsUtGetProgVol(short, short);
extern void clearSequenceState(void);
extern void enableSequenceHold(void);
extern void setSequenceToneMode(short, short, unsigned char);
extern void setReverbDepth(short, short);
extern void setNrpnLsb(short, short, unsigned char);
extern void setNrpnMsb(short, short, unsigned char);
extern void setRpnLsb(short, short, unsigned char);
extern void setRpnMsb(short, short, unsigned char);
extern void resetSequenceChannel(short, short, unsigned char);

void handleSequenceControl(short seq, short track, unsigned char control) {
    SoundTrack *t = &gSoundTracks[seq][track];
    short channel = t->channel;
    unsigned char value = *t->cursor++;
    switch (control) {
    case 0:
        t->bank = value;
        t->delta = readSequenceDelta(seq, track);
        return;
    case 1:
        setVibratoWidth(seq, track, value);
        return;
    case 5:
        setPortamentoTime(seq, track, value);
        return;
    case 6:
        applySequenceParameter(seq, track, value);
        return;
    case 7:
        t->volume[channel] = value;
        t->delta = readSequenceDelta(seq, track);
        return;
    case 10:
        t->pan[channel] = value;
        t->delta = readSequenceDelta(seq, track);
        return;
    case 11:
        t->volume[channel] = value * SsUtGetProgVol(t->bank, t->program[channel]) / 127;
        t->delta = readSequenceDelta(seq, track);
        return;
    case 64:
        if (value < 64) clearSequenceState();
        else enableSequenceHold();
        t->delta = readSequenceDelta(seq, track);
        return;
    case 65:
        setSequenceToneMode(seq, track, value);
        return;
    case 91:
        setReverbDepth(value, value);
        t->delta = readSequenceDelta(seq, track);
        return;
    case 98:
        setNrpnLsb(seq, track, value);
        return;
    case 99:
        setNrpnMsb(seq, track, value);
        return;
    case 100:
        setRpnLsb(seq, track, value);
        return;
    case 101:
        setRpnMsb(seq, track, value);
        return;
    case 121:
        resetSequenceChannel(seq, track, value);
        return;
    }
    t->delta = readSequenceDelta(seq, track);
}
