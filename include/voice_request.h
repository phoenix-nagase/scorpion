#ifndef VOICE_REQUEST_H
#define VOICE_REQUEST_H

typedef struct {
    unsigned char tones, bank, key, fine, volume, pan, program, index;
    unsigned short pad;
    unsigned char programVolume, programPan, tone, toneVolume, tonePan, priority;
    unsigned char center, shift, minNote, maxNote, mode, reserved;
    short seq, sample, voice, offset, toneIndex;
} VoiceRequest;
extern VoiceRequest gVoiceRequest;

#endif
