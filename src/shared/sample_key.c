#include "voice_request.h"
#include "voice.h"
typedef struct { unsigned short field0, left, right, value; } VoiceVolume;
extern VoiceVolume gTrackVolumes[];
extern short gVoiceBankMode;
extern unsigned char *gSelectedHeader;
extern unsigned short gVoiceReverbLow, gVoiceReverbHigh;
void keySampleVoice(int unused, short pitch) {
    unsigned base, left, right, l, r;
    unsigned oldHigh;
    /* FAKE(asm): preserve temporary register allocation. */
    register unsigned pan __asm__("$4");
    unsigned short off;
    int gain = gSelectedHeader[24] * 16383;
    l = gVoiceRequest.volume * gain / 16129;
    base = l * gVoiceRequest.programVolume * gVoiceRequest.toneVolume / 16129;
    l = base * gTrackVolumes[gVoiceRequest.seq].left / 127;
    r = base * gTrackVolumes[gVoiceRequest.seq].right / 127;
    off = (short)gVoiceRequest.voice * 8;
    pan = gVoiceRequest.tonePan;
    if (pan < 64) {
        left = l;
        right = r * pan / 64;
    } else {
        right = r;
        left = l * (127 - pan) / 64;
    }
    if (gVoiceRequest.programPan < 64) right = right * gVoiceRequest.programPan / 64;
    else left = left * (127 - gVoiceRequest.programPan) / 64;
    if (gVoiceRequest.pan < 64) right = right * gVoiceRequest.pan / 64;
    else left = left * (127 - gVoiceRequest.pan) / 64;
    if (gVoiceBankMode == 1) {
        if (left < right) left = right;
        else right = left;
    }
    left = left * left / 16383;
    right = right * right / 16383;
    ((short *)gVoiceShadow)[off + 2] = pitch;
    ((short *)gVoiceShadow)[off] = left;
    ((short *)gVoiceShadow)[off + 1] = right;
    gVoiceDirty[(short)gVoiceRequest.voice] |= 7;
    gVoiceChannels[(short)gVoiceRequest.voice].level = pitch;
    gVoiceChannels[(short)gVoiceRequest.voice].active = 1;
    if ((short)gVoiceRequest.voice < 16) {
        left = 1 << (short)gVoiceRequest.voice;
        right = 0;
    } else {
        left = 0;
        right = 1 << ((short)gVoiceRequest.voice - 16);
    }
    if (gVoiceRequest.mode & 4) {
        gVoiceReverbLow = left | gVoiceReverbLow;
        gVoiceReverbHigh = right | gVoiceReverbHigh;
    } else {
        gVoiceReverbLow &= ~left;
        gVoiceReverbHigh &= ~right;
    }
    {
        unsigned oldLow = gKeyOnLow;
        oldHigh = gKeyOnHigh;
        /* FAKE(asm): keep the key-on reads together. */
        __asm__ volatile("# key off");
        gKeyOnLow = left | oldLow;
        gKeyOffLow &= ~gKeyOnLow;
        gKeyOnHigh = right | oldHigh;
        gKeyOffHigh &= ~gKeyOnHigh;
    }
}
