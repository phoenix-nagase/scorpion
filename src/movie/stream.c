#include "cd.h"

int gMovieStatus = 0, gMovieFrameLimit = 0;
u32 *gMovieInputs[2] = {0, 0};
u32 *gMovieOutput = 0, *gMovieRing = 0;

void setMovieBuffers(u32 *a, u32 *b, u32 *ring, u32 *output) {
    gMovieInputs[0] = a;
    gMovieInputs[1] = b;
    gMovieRing = ring;
    gMovieOutput = output;
}

int gMovieWidth = 0, gMovieHeight = 0;
int gMovieOffsetX = 0, gMovieOffsetY = 0;
int gMovieFrame = 0;

typedef struct MovieRect {
    s16 x, y, w, h;
} MovieRect;

typedef struct MovieDisplay {
    int input;
    int output, ready;
    MovieRect buffers[2];
    MovieRect slice;
} MovieDisplay;

extern MovieDisplay gMovieDisplay;

void setMovieRects(int x0, int y0, int x1, int y1) {
    gMovieDisplay.buffers[0].x = x0;
    gMovieDisplay.buffers[0].y = y0;
    gMovieDisplay.buffers[0].w = 480;
    gMovieDisplay.buffers[0].h = 240;
    gMovieDisplay.buffers[1].x = x1;
    gMovieDisplay.buffers[1].y = y1;
    gMovieDisplay.buffers[1].w = 480;
    gMovieDisplay.buffers[1].h = 240;
    gMovieDisplay.slice.x = x0;
    gMovieDisplay.slice.y = y0;
    gMovieDisplay.slice.w = 24;
    gMovieDisplay.slice.h = 240;
}

void func_800350C8(int, int, int);
void func_8002DA50(int, int, int);
void func_80024A18(int);
void func_80024BA0(DmaCallback);
void uploadMovieSlice(void);
void func_80028FDC(u32 *, int);
void func_80029164(int, int, int, int, int);
void startMovieStream(void);

void initMovieStream(int frame) {
    gMovieStatus = 0;
    gMovieDisplay.ready = 0;
    gMovieDisplay.output = 0;
    gMovieDisplay.input = 0;
    gMovieHeight = 0;
    gMovieWidth = 0;
    gMovieOffsetY = 0;
    gMovieOffsetX = 0;
    gMovieFrame = 0;
    func_800350C8(0, 0, 1);
    func_8002DA50(0, 127, 127);
    func_80024A18(0);
    func_80024BA0(uploadMovieSlice);
    func_80028FDC(gMovieRing, 32);
    func_80029164(1, 1, frame, 0, 0);
    startMovieStream();
}

void func_80029084(void);

void stopMovieStream(void) {
    u8 mode = 0x80;

    func_80024A18(0);
    CdControlB(14, &mode, 0);
    func_80024BA0(0);
    func_80029084();
    CdDataSyncCallback(0);
    setDiscCallback(0);
    CdControlB(9, 0, 0);
}

extern int gMoviePending;
void cdStreamReady(); /* PROTO: called directly here without the usual CD callback arguments */
void func_80025FA0(MovieRect *, u32 *);
void func_80024B1C(u32 *, int);

void uploadMovieSlice(void) {
    u32 pad[2]; /* FAKE(pad): preserve the callback stack frame */

    if (gMoviePending) {
        cdStreamReady();
        gMoviePending = 0;
    }

    func_80025FA0(&gMovieDisplay.slice, gMovieOutput);
    gMovieDisplay.slice.x += gMovieDisplay.slice.w;
    if (gMovieDisplay.slice.x < gMovieDisplay.buffers[gMovieDisplay.output].x +
                                gMovieDisplay.buffers[gMovieDisplay.output].w + gMovieOffsetX) {
        func_80024B1C(gMovieOutput, (384 * ((gMovieDisplay.slice.w - 1) / 24 + 1) *
                                             ((gMovieDisplay.slice.h - 1) / 16 + 1)) >> 1);
    } else {
        gMovieDisplay.ready = 1;
        gMovieDisplay.output = !gMovieDisplay.output;
        gMovieDisplay.slice.x = gMovieDisplay.buffers[gMovieDisplay.output].x + gMovieOffsetX;
        gMovieDisplay.slice.y = gMovieDisplay.buffers[gMovieDisplay.output].y + gMovieOffsetY;
    }

}

u32 *getMovieChunk(void);
void func_80024A5C(u32 *, u32 *);
void func_80029240(u32 *);

int nextMovieFrame(void) {
    int timeout = 0x800000;
    u32 *data;

    while (!(data = getMovieChunk())) {
        if (gMovieStatus == 3) {
            return -2;
        }

        if (!--timeout) {
            return -1;
        }

    }

    gMovieDisplay.input = !gMovieDisplay.input;
    func_80024A5C(data, gMovieInputs[gMovieDisplay.input]);
    func_80029240(data);
    return 0;
}

typedef struct MovieHeader {
    u32 unknown[2], frame, size;
    u16 width, height;
    u32 signature[2];
} MovieHeader;

int func_8002933C(u32 **, MovieHeader **);

u32 *getMovieChunk(void) {
    int timeout = 0x800000;
    u32 *data;
    MovieHeader *header;

    while (func_8002933C(&data, &header)) {
        if (!--timeout) {
            return 0;
        }

    }

    if (data[0] != header->signature[0] || data[1] != header->signature[1]) {
        gMovieStatus = 3;
        return 0;
    }

    if (gMovieWidth != header->width || gMovieHeight != header->height) {
        gMovieWidth = header->width;
        gMovieHeight = header->height;
        gMovieDisplay.buffers[0].w = gMovieDisplay.buffers[1].w = (header->width * 3) / 2;
        gMovieDisplay.buffers[0].h = gMovieDisplay.buffers[1].h = header->height;
        gMovieDisplay.slice.h = gMovieHeight;
        gMovieOffsetX = (480 - gMovieDisplay.buffers[gMovieDisplay.output].w) / 2;
        gMovieOffsetY = (240 - gMovieDisplay.buffers[gMovieDisplay.output].h) / 2;
        gMovieDisplay.slice.x = gMovieDisplay.buffers[gMovieDisplay.output].x + gMovieOffsetX;
        gMovieDisplay.slice.y = gMovieDisplay.buffers[gMovieDisplay.output].y + gMovieOffsetY;
    }

    gMovieFrame = header->frame;
    if (header->frame >= gMovieFrameLimit) {
        gMovieFrameLimit = 0;
    }

    return data;
}

void func_800258B0(int);

void waitMovieFrame(void) {
    volatile int timeout = 0x800000;

    while (!gMovieDisplay.ready) {
        if (!--timeout) {
            func_80024A18(1);
            func_800258B0(1);
            gMovieDisplay.ready = 1;
            gMovieDisplay.output = !gMovieDisplay.output;
            gMovieDisplay.slice.x = gMovieDisplay.buffers[gMovieDisplay.output].x + gMovieOffsetX;
            gMovieDisplay.slice.y = gMovieDisplay.buffers[gMovieDisplay.output].y + gMovieOffsetY;
        }

    }

    gMovieDisplay.ready = 0;
}

extern DiscPos gMoviePosition;

void startMovieStream(void) {
    while (!CdControl(0x15, &gMoviePosition, 0)) {
    }

    while (!CdRead2(0x1C0)) {
    }

}
