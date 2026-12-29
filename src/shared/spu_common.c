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

int readSpuState(SoundState *out) {
    out->mainLeft = gSpuRegisters[0xC0];
    out->mainRight = gSpuRegisters[0xC1];
    out->reverbLeft = gSpuRegisters[0xC2];
    out->reverbRight = gSpuRegisters[0xC3];
    out->cdLeft = gSpuRegisters[0xD8];
    out->cdRight = gSpuRegisters[0xD9];
    out->cdReverb = (gSpuRegisters[0xD5] >> 2) & 1;
    out->cdMix = gSpuRegisters[0xD5] & 1;
    out->extLeft = gSpuRegisters[0xDA];
    out->extRight = gSpuRegisters[0xDB];
    out->extReverb = (gSpuRegisters[0xD5] >> 3) & 1;
    out->extMix = (gSpuRegisters[0xD5] >> 1) & 1;
    out->noiseClock = (gSpuRegisters[0xD5] & 0x3F00) >> 8;
    out->reverbEnabled = (gSpuRegisters[0xD5] >> 7) & 1;
    out->transferMode = (gSpuRegisters[0xD6] & 14) >> 1;
    out->field2A = gSpuRegisters[0xD6] & 1;
    out->keyStatus = ((unsigned int)gSpuRegisters[0xCF] << 16) | gSpuRegisters[0xCE];
    out->status = gSpuRegisters[0xD7];
    return 0;
}
