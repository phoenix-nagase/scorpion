/* PAL uses a later counter window for synchronizing a frame. */
#ifdef REGION_EUR
#define FRAME_EARLY 303
#define FRAME_WAIT 332
#define FRAME_WINDOW 542
#define TRANSITION_DURATION 265
#define TRANSITION_FADE 165
#else
#define FRAME_EARLY 271
#define FRAME_WAIT 300
#define FRAME_WINDOW 510
#define TRANSITION_DURATION 315
#define TRANSITION_FADE 195
#endif
