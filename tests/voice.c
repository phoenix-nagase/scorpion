#include <assert.h>
#include <stdio.h>
#include "../src/shared/voice_volume.c"
#include "../src/shared/voice_silence.c"
#include "../src/shared/voice_reset.c"
#include "../src/shared/voice_clear.c"
#include "../src/shared/sound_levels.c"
#include "../src/shared/spu_coalesce.c"
#include "../src/shared/sequence_table.c"
#include "../src/shared/voice_pitch.c"

static Voice registers[26];
Voice *gVoiceRegisters = registers;
Voice gVoiceShadow[24];
Channel gVoiceChannels[24];
unsigned char gVoiceDirty[24], gVoiceCount = 24;
unsigned short gCurrentVoice, gKeyOnLow, gKeyOnHigh, gKeyOffLow, gKeyOffHigh;
Volume gTrackVolumes[34];
short gVolumeIndex;

SoundBlock *gSpuBlocks;
int gSpuBlockIndex;
SoundTrack *gSoundTracks[2];
short gSequenceCount, gTrackCount;
unsigned char gVoiceKey, gVoiceCenter, gVoiceFine, gProgramIndex, gVoiceTone;
unsigned short gVoicePitchTable[192];
SequenceTone *gSoundTones;

static void test_blocks(void) {
    SoundBlock blocks[] = {
        {0x1010, 16}, {FREE | 0x1020, 16}, {FREE | 0x1030, 16}, {LAST | 0x1040, 64}
    };
    gSpuBlocks = blocks;
    gSpuBlockIndex = 3;
    coalesceSpuBlocks();
    assert(gSpuBlockIndex == 1);
    assert(blocks[0].start == 0x1010 && blocks[0].size == 16);
    assert(blocks[1].start == (LAST | 0x1020) && blocks[1].size == 96);
    gSpuBlocks = NULL;
}

static void test_tracks(void) {
    SoundTrack tracks[6] = {0};
    SequenceTone tone = {0};
    tracks[5].fadeTicks = 9;
    setSequenceTable(tracks, 2, 3);
    assert(gSequenceCount == 2 && gTrackCount == 3);
    assert(gSoundTracks[1] == tracks + 3);
    assert(!tracks[5].fadeTicks && tracks[5].field74 == 127);
    gSoundTracks[0] = gSoundTracks[1] = NULL;

    gVoicePitchTable[0] = 4096;
    gVoicePitchTable[15] = 4300;
    gVoiceFine = 255;
    assert(currentVoicePitch() == 4300);
    gSoundTones = &tone;
    tone.center = 60;
    assert(calculateVoicePitch(48, 0) == 2048);
    assert(calculateVoicePitch(72, 0) == 8192);
    gSoundTones = NULL;
}

int main(void) {
    test_blocks();
    test_tracks();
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
