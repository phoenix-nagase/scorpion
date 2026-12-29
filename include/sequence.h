#ifndef SEQUENCE_H
#define SEQUENCE_H

typedef struct {
    unsigned int reserved0;
    unsigned char *cursor;
    unsigned char pad08[4];
    unsigned char *loopStart;
    unsigned char loopActive, field11, channel, rpnLsb, rpnMsb, nrpnLsb, nrpnMsb;
    unsigned char pad17[16];
    unsigned char loopPending, loopCount, rpnCount, nrpnCount, field2B;
    unsigned char program[16];
    unsigned char pad3C[14];
    short bank;
    unsigned char pad4C[52];
    unsigned int total, reserved84, delta;
    unsigned char pad8C[28];
} SoundTrack;

extern SoundTrack *gSoundTracks[];
extern unsigned int readSequenceDelta(short, short);

#endif
