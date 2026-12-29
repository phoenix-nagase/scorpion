#ifndef SEQUENCE_H
#define SEQUENCE_H

typedef struct {
    unsigned int reserved0;
    unsigned char *cursor;
    unsigned char *start;
    unsigned char *loopStart;
    unsigned char loopActive, field11, channel, rpnLsb, rpnMsb, nrpnLsb, nrpnMsb;
    unsigned char pan[16];
    unsigned char loopPending, loopCount, rpnCount, nrpnCount, playing;
    unsigned char program[16];
    short fadeAmount, fadeValue, fadeStep, tempoStep;
    short field44, field46, resolution;
    short bank;
    short volume[16];
    short countdown, step, initialStep, field72, field74, left, right, field7A;
    unsigned int initialDelta;
    unsigned int total, initialTempo, delta;
    unsigned int tempo, flags;
    unsigned int field94, fadeTicks, field9C, tempoTicks, targetTempo;
} SoundTrack;

typedef struct {
    unsigned char priority, mode, volume, pan;
    unsigned char center, shift, minNote, maxNote;
    unsigned char vibratoWidth, vibratoTime, portamentoWidth, portamentoTime;
    unsigned char bendMin, bendMax, reserved[2];
    short adsr1, adsr2, program, sample, extra[4];
} SequenceTone;

typedef struct {
    unsigned char tones, volume, priority, mode, pan, reserved;
    unsigned short attributes;
    unsigned int fields[2];
} SoundProgram;

extern SoundTrack *gSoundTracks[];
extern unsigned int readSequenceDelta(short, short);

#endif
