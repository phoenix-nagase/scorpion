#include <assert.h>
#include <stdio.h>
#include "../src/shared/voice_volume.c"
#include "../src/shared/voice_silence.c"
#include "../src/shared/voice_reset.c"
#include "../src/shared/voice_clear.c"
#include "../src/shared/sound_levels.c"

static Voice registers[26];
Voice *gVoiceRegisters = registers;
Voice gVoiceShadow[24];
Channel gVoiceChannels[24];
unsigned char gVoiceDirty[24], gVoiceCount = 24;
unsigned short gCurrentVoice, gKeyOnLow, gKeyOnHigh, gKeyOffLow, gKeyOffHigh;
Volume gTrackVolumes[34];
short gVolumeIndex;

int main(void) {
    short l, r;
    assert(sizeof(Voice) == 16 && sizeof(Channel) == 24);
    gKeyOnLow = 0xffff;
    gKeyOnHigh = 0xff;
    resetVoices();
    assert(gKeyOffLow == 0xffff && gKeyOffHigh == 0xff);
    assert(!gKeyOnLow && !gKeyOnHigh);
    assert(registers[23].adsr1 == 0x80ff && registers[0].pitch == 4096);
    gVoiceChannels[15].sequence = gVoiceChannels[16].sequence = 8;
    gKeyOffLow = gKeyOffHigh = 0;
    silenceSequence(8);
    assert(gKeyOffLow == 0x8000 && gKeyOffHigh == 1);
    assert(!setScaledVoiceVolume(23, 127, -12));
    assert(gVoiceShadow[23].left == 16383 && gVoiceDirty[23] == 3);
    registers[23] = gVoiceShadow[23];
    assert(!getScaledVoiceVolume(23, &l, &r) && l == 127 && r == -12);
    assert(setVoiceVolume(-1, 0, 0) == -1 && getVoiceVolume(24, &l, &r) == -1);
    assert(setVoiceEnvelope(23, 1, 0, 0, 1, 2) == -1);
    assert(!setVoiceEnvelope(23, 0, 0, 0, 1, 2) && gVoiceDirty[23] == 0x33);
    gVoiceChannels[0].active = 1;
    registers[25].pitch = registers[25].start = 1;
    clearActiveVoices();
    assert(!registers[25].pitch && !registers[25].start && !gVoiceChannels[0].active);
    gTrackVolumes[33].left = 20;
    assert(readSequenceVolume(0x121, &l, &r) == 33 && l == 20 && !r);
    assert(readLeftVolume(34) == -1 && readRightVolume(-1) == -1);
    puts("Voice tests passed");
    return 0;
}
