#include "voice.h"

typedef struct { short field0, left, right, value; } Volume;
extern Volume gTrackVolumes[];
extern short gVolumeIndex;

int setTrackVolume(short seq, unsigned short left, unsigned short right, short update) {
    short i, off;
    short *index = &gVolumeIndex;
    unsigned short l, r;
    *index = seq & 255;
    if (*index < 34) {
        gTrackVolumes[*index].left = left;
        /* FAKE(asm): reload the global index after the volume store. */
        __asm__("" ::: "memory");
        gTrackVolumes[*index].right = right;
        /* FAKE(asm): reload the global index after the volume store. */
        __asm__("" ::: "memory");
        if ((unsigned short)gTrackVolumes[*index].left >= 128) gTrackVolumes[*index].left = 127;
        if ((unsigned short)gTrackVolumes[*index].right >= 128) gTrackVolumes[*index].right = 127;
        l = left * 129;
        r = right * 129;
        if (update == 1) {
            for (i = 0; i < gVoiceCount; i++) {
                if ((unsigned char)gVoiceChannels[i].sequence == (seq & 255)) {
                    off = i * 8;
                    ((short *)gVoiceShadow)[off] = l;
                    ((short *)gVoiceShadow)[off + 1] = r;
                    gVoiceDirty[i] |= 3;
                }
            }
        }
        return seq & 255;
    }
    return -1;
}
