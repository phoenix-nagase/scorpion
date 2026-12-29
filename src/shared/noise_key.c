#include "voice.h"

typedef struct { unsigned short field0, left, right, value; } VoiceVolume;
extern VoiceVolume gTrackVolumes[];
extern short gVolumeIndex, gVoiceBankMode;
extern unsigned char gVoicePan, gProgramVolume, gProgramPan, gToneVolume, gTonePan, gToneMode;
extern unsigned char gVoiceKey, gVoiceCenter;
extern unsigned short gVoiceReverbLow, gVoiceReverbHigh;

void keyNoiseVoice(unsigned char i) {
    unsigned left, right;
    unsigned out;
    /* FAKE(asm): preserve temporary register allocation. */
    register unsigned masked __asm__("$4");
    /* FAKE(asm): preserve temporary register allocation. */
    register unsigned pan __asm__("$6");
    short low, high;
    /* FAKE(asm): preserve temporary register allocation. */
    register unsigned short ctrl __asm__("$9");
    short scratch[2]; /* FAKE(pad): preserve the local frame. */
    left = gTrackVolumes[gVolumeIndex].left * 129;
    right = gTrackVolumes[gVolumeIndex].right * 129;
    left = left * gProgramVolume / 127;
    right = right * gProgramVolume / 127;
    left = left * gToneVolume / 127;
    ctrl = ((unsigned short *)gVoiceRegisters)[213];
    right = right * gToneVolume / 127;
    pan = gTonePan;
    if (pan < 64) out = right * pan / 64;
    else { out = right; left = left * (127 - pan) / 64; }
    pan = gProgramPan;
    if (pan < 64) out = out * pan / 64;
    else left = left * pan / 64;
    pan = gVoicePan;
    if (pan < 64) out = pan * out / 64;
    else left = left * (127 - pan) / 64;
    if (gVoiceBankMode == 1) {
        if (left < out) left = out;
        else out = left;
    }
    masked = ctrl & 0xC0FF;
    ctrl = masked | (((gVoiceKey - gVoiceCenter) & 63) << 8);
    ((unsigned short *)gVoiceRegisters)[213] = ctrl;
    gVoiceShadow[i].right = out;
    gVoiceShadow[i].left = left;
    gVoiceDirty[i] |= 3;
    if (i < 16) {
        low = 1 << i;
        high = 0;
    } else {
        low = 0;
        high = 1 << (i - 16);
    }
    gVoiceChannels[i].level = 10;
    gVoiceChannels[i].active = 1;
    gKeyOnLow |= low;
    gKeyOnHigh |= high;
    gKeyOffLow &= ~gKeyOnLow;
    gKeyOffHigh &= ~gKeyOnHigh;
    if (gToneMode & 4) {
        gVoiceReverbLow |= low;
        gVoiceReverbHigh |= high;
    } else {
        gVoiceReverbLow &= ~low;
        gVoiceReverbHigh &= ~high;
    }
    ((short *)gVoiceRegisters)[202] = low;
    ((short *)gVoiceRegisters)[203] = high;
}
