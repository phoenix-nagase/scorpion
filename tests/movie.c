#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "file_entry.h"
#include "../src/movie/stream.c"

_Static_assert(sizeof(FileEntry) == 16 && offsetof(FileEntry, sectors) == 6 &&
               offsetof(FileEntry, pos) == 12, "shared loader record");
_Static_assert(sizeof(MovieDisplay) == 36, "display state size");

static u32 inputs[2][MOVIE_INPUT_WORDS], output[MOVIE_OUTPUT_WORDS], ring[MOVIE_RING_WORDS];
static MovieHeader header;
static u32 payload[2] = {17, 29};
static DmaCallback callback;
static int uploads, decodes, releases, pendingCalls;
int gStreamPending;

void setSoundMix(u8 a, u8 b, u8 c) {
    (void)a; (void)b; (void)c;
}
void setInputVolume(u8 input, short l, short r) {
    (void)input; (void)l; (void)r;
}
void DecDCTReset(int mode) {
    (void)mode;
}
int ResetGraph(int mode) {
    (void)mode;
    return 0;
}
void DecDCToutCallback(DmaCallback cb) {
    callback = cb;
}
DmaCallback CdDataSyncCallback(DmaCallback cb) {
    (void)cb;
    return 0;
}
DiscCallback setDiscCallback(DiscCallback cb) {
    (void)cb;
    return 0;
}
int CdControlB(u8 op, u8 *param, u8 *result) {
    (void)op; (void)param; (void)result;
    return 1;
}
int CdControl(u8 op, DiscPos *pos, u8 *result) {
    (void)op; (void)pos; (void)result;
    return 1;
}
int CdRead2(int mode) {
    (void)mode;
    return 1;
}
void stopStreamRing(void) {}
void setStreamMode(int a, int b, int frame, DmaCallback cb, DmaCallback end) {
    (void)a; (void)b; (void)frame; (void)cb; (void)end;
}
void setStreamRing(RingEntry *entries, int count) {
    assert((void *)entries == ring && count == 32);
}
void cdStreamReady(void) {
    pendingCalls++;
}
int getStreamFrame(u32 **data, RingEntry **info) {
    *data = payload;
    *info = (RingEntry *)&header;
    return 0;
}
int releaseStreamFrame(u32 *data) {
    assert(data == payload);
    releases++;
    return 0;
}
void DecDCTvlc(u32 *data, u32 *dest) {
    assert(data == payload && dest == inputs[1 - decodes]);
    decodes++;
}
int LoadImage(GpuRect *rect, u32 *pixels) {
    assert(pixels == output && rect->x == uploads * 24 && rect->y == 0);
    assert(rect->w == 24 && rect->h == 240);
    uploads++;
    return 0;
}
void DecDCTout(u32 *dest, int words) {
    assert(dest == output && words == 2880);
}

int main(void) {
    setMovieBuffers(inputs[0], inputs[1], ring, output);
    setMovieRects(0, 0, 0, 240);
    initMovieStream(2);
    assert(callback == uploadMovieSlice);
    gMovieFrameLimit = 2;
    header.frame = 1;
    header.width = 320;
    header.height = 240;
    memcpy(header.signature, payload, sizeof(payload));
    assert(nextMovieFrame() == 0 && gMovieFrameLimit == 2);
    gStreamPending = 1;
    for (int i = 0; i < 20; i++) {
        assert(!gMovieDisplay.ready);
        callback();
    }
    assert(pendingCalls == 1 && uploads == 20 && gMovieDisplay.ready);
    assert(gMovieDisplay.output == 1 && gMovieDisplay.slice.y == 240);
    waitMovieFrame();
    assert(!gMovieDisplay.ready);
    header.frame++;
    header.width = 256;
    header.height = 192;
    assert(nextMovieFrame() == 0 && !gMovieFrameLimit);
    assert(gMovieDisplay.slice.x == 48 && gMovieDisplay.slice.y == 264);
    header.signature[1]++;
    assert(nextMovieFrame() == -2 && gMovieStatus == 3);
    assert(decodes == 2 && releases == 2);
    stopMovieStream();
    assert(!callback);
    puts("Movie tests passed");
    return 0;
}
