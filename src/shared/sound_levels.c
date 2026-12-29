typedef struct { short field0, left, right, value; } Volume;
extern Volume gTrackVolumes[];
extern short gVolumeIndex;

int readSequenceVolume(short seq, short *left, short *right) {
    short *index = &gVolumeIndex;
    *index = seq & 255;
    if (*index < 34) {
        *left = gTrackVolumes[*index].left;
        *right = gTrackVolumes[*index].right;
        return *index;
    }
    return -1;
}

int readLeftVolume(short seq) {
    short *index = &gVolumeIndex;
    *index = seq & 255;
    if (*index < 34) {
        return gTrackVolumes[*index].left;
    }
    return -1;
}

int readRightVolume(short seq) {
    short *index = &gVolumeIndex;
    *index = seq & 255;
    if (*index < 34) {
        return gTrackVolumes[*index].right;
    }
    return -1;
}

int readSequenceValue(short seq, short *value) {
    short *index = &gVolumeIndex;
    *index = seq & 255;
    if (*index < 34) {
        *value = gTrackVolumes[*index].value;
        return *index;
    }
    return -1;
}
