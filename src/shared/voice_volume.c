#include "voice.h"

int setVoiceEnvelope(short i, short bank, short program, short note, short first, short second) {
    short temp[2]; /* FAKE(pad): retain the original stack frame */
    (void)temp;
    if ((unsigned short)i < 24) {
        if (gVoiceChannels[i].bank != bank) return -1;
        if (gVoiceChannels[i].program != program) return -1;
        if (gVoiceChannels[i].note != note) return -1;
        gVoiceShadow[i].adsr1 = first;
        gVoiceShadow[i].adsr2 = second;
        gVoiceDirty[i] |= 0x30;
        return 0;
    }
    return -1;
}

int getVoiceVolume(short i, short *left, short *right) {
    if ((unsigned short)i < 24) {
        *left = gVoiceRegisters[i].left;
        *right = gVoiceRegisters[i].right;
        return 0;
    }
    return -1;
}

int setVoiceVolume(short i, short left, short right) {
    short temp[2]; /* FAKE(pad): retain the original stack frame */
    (void)temp;
    if ((unsigned short)i < 24) {
        gVoiceShadow[i].left = left;
        gVoiceShadow[i].right = right;
        gVoiceDirty[i] |= 3;
        return 0;
    }
    return -1;
}

int getScaledVoiceVolume(short i, short *left, short *right) {
    short l, r;
    if ((unsigned short)i < 24) {
        l = gVoiceRegisters[i].left;
        r = gVoiceRegisters[i].right;
        *left = l / 129;
        *right = r / 129;
        return 0;
    }
    return -1;
}

int setScaledVoiceVolume(short i, short left, short right) {
    short temp[2]; /* FAKE(pad): retain the original stack frame */
    (void)temp;
    if ((unsigned short)i < 24) {
        left *= 129;
        right *= 129;
        gVoiceShadow[i].left = left;
        gVoiceShadow[i].right = right;
        gVoiceDirty[i] |= 3;
        return 0;
    }
    return -1;
}

int checkVoiceIndex(short i) {
    if ((unsigned short)i < 24) {
        __asm__(""); /* FAKE(asm): keep the success branch */
        return 0;
    }
    return -1;
}

int checkVoiceSlot(short i) {
    if ((unsigned short)i < 24) {
        __asm__(""); /* FAKE(asm): keep the success branch */
        return 0;
    }
    return -1;
}
