#ifndef SPU_STATE_H
#define SPU_STATE_H

typedef struct {
    unsigned int mask;
    unsigned short mainLeft, mainRight, reverbLeft, reverbRight;
    unsigned short cdLeft, cdRight;
    int cdReverb, cdMix;
    unsigned short extLeft, extRight;
    int extReverb, extMix;
    unsigned short noiseClock, reverbEnabled, transferMode, field2A;
    unsigned int keyStatus;
    unsigned short status;
} SoundState;

extern volatile unsigned short *gSpuRegisters;

#endif
