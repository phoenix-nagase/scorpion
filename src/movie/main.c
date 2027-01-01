#include "movie.h"
#include "file_entry.h"

extern MovieMix gMovieMix;
extern void ResetCallback(void), StopCallback(void);
extern void CdInit(int), initGameSoundRegisters(void); /* PROTO: this caller clears the argument register */
extern int initMoviePad(int), playMovie(u8 *, int, int, int);
extern void ChangeClearPAD(int), SetVideoMode(int), ResetGraph(int), SetGraphDebug(int);
extern void ClearImage(GpuRect *, int, int, int);
u32 gMovieInputBuffer0[MOVIE_INPUT_WORDS];
u32 gMovieInputBuffer1[MOVIE_INPUT_WORDS];
u32 gMovieOutputBuffer[MOVIE_OUTPUT_WORDS];
u32 gMovieRingBuffer[MOVIE_RING_WORDS];
extern void setMovieBuffers(u32 *, u32 *, u32 *, u32 *), setMovieRects(int, int, int, int);
extern void stopSoundTick(void), closeSoundDriver(void), disableCounterIrq(void), stopMoviePad(void);

#define MODE (*(int *)0x80010000)
#define SOUND (*(int *)0x8001001C)
extern s16 gSharedMovieIndex;
#define MOVIE gSharedMovieIndex
#define NEXT (*(int *)0x800101C0)
#define FILES ((FileEntry *)0x800101F4)

void main(void) {
    MovieMix mix;
    GpuRect rect;
    int padStatus, mask;
    register int frames __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int id __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int *mode __asm__("$17") = (int *)0x80010000; /* FAKE(asm): preserve register allocation */
    register FileEntry *files __asm__("$18") = FILES; /* FAKE(asm): preserve register allocation */
    register u8 *pos __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register u16 sectors __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int length __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int scaled __asm__("$2"); /* FAKE(asm): preserve register allocation */

    mix = gMovieMix;
    ResetCallback();
    CdInit(0);
    initGameSoundRegisters();
    padStatus = initMoviePad(0);
    ChangeClearPAD(0);
#ifdef REGION_EUR
    SetVideoMode(1);
#else
    SetVideoMode(0);
#endif
    ResetGraph(0);
    SetGraphDebug(0);
    CdMix(mix.mode[SOUND]);
    rect.x = 0;
    rect.y = 0;
    rect.w = 960;
#ifdef REGION_EUR
    rect.h = 511;
#else
    rect.h = 480;
#endif
    ClearImage(&rect, 0, 0, 0);
    setMovieBuffers(gMovieInputBuffer0, gMovieInputBuffer1, gMovieRingBuffer, gMovieOutputBuffer);
    setMovieRects(0, 0, 0, 240);
    mask = !(MOVIE & 0x8000) << 11;
    if (padStatus == -1)
        mask = 0;
    id = MOVIE & 0x7FFF;
#ifdef REGION_EUR
    sectors = files[id].sectors / 10u;
    playMovie((u8 *)&files[id].pos, sectors * 99 / 100, 0, mask);
#else
    sectors = files[id].sectors / 5u;
    __asm__("" : "=r"(sectors) : "0"(sectors)); /* FAKE(asm): preserve load and argument order */
    length = sectors & 0xFFFF;
    pos = (u8 *)&files[id].pos;
    __asm__("" : "=r"(length) : "0"(length)); /* FAKE(asm): preserve load and argument order */
    scaled = length << 1;
    scaled += length;
    length = scaled << 5;
    scaled += length;
    frames = scaled / 100;
    if (id == 259)
        frames -= 45;
    playMovie(pos, frames, 0, mask);
#endif
    CdControlB(9, 0, 0);
    switch (MOVIE & 0x7FFF) {
    case 258:
        *mode = 1;
        NEXT = 1;
        MOVIE = 259;
        break;
    case 259:
        *mode = 4;
        NEXT = 4;
        break;
    case 260:
        *mode = 4;
        NEXT = 4;
        break;
    }
    stopSoundTick();
    closeSoundDriver();
    disableCounterIrq();
    stopMoviePad();
#ifdef REGION_EUR
    StopCallback();
    ResetGraph(3);
#else
    ResetGraph(3);
    StopCallback();
#endif
}
