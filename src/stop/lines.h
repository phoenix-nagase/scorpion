/* STOP row pointers and script handler records. Text stays on the disc. */
extern const unsigned char gStopScrollText[], gStopBlankLine[], gStopEndMarker[];

#ifdef REGION_JPN
#define ROW(japan, west) (gStopScrollText + (japan))
#else
#define ROW(japan, west) (gStopScrollText + (west))
#endif

const unsigned char *gStopLines[] = {
    ROW(0x000, 0x1ec), ROW(0x020, 0x1cc), ROW(0x040, 0x1a8),
    ROW(0x064, 0x184), ROW(0x088, 0x174), gStopBlankLine,
    ROW(0x098, 0x154), ROW(0x0b8, 0x134), ROW(0x0d8, 0x118), gStopBlankLine,
    ROW(0x0f4, 0x0f4), ROW(0x118, 0x0d0), ROW(0x13c, 0x0ac),
    ROW(0x160, 0x0a0), gStopBlankLine,
    ROW(0x16c, 0x080), ROW(0x18c, 0x05c), ROW(0x1b0, 0x038),
    ROW(0x1d4, 0x020), gStopBlankLine, ROW(0x1ec, 0x000), gStopEndMarker
};
#undef ROW
