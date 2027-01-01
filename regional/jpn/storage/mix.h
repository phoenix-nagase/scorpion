/* FAKE(asm): keep the two four-byte mix buffers in registers. */
#define MIX_POINTER(p, a) __asm__("" : "=r"(p) : "0"(a))

void initMenuCdMix(void) {
    register u8 *mix __asm__("$2"); /* FAKE(asm): retain the stereo and mute pointers in v0 */
    if (!gMenuCdMono) {
        MIX_POINTER(mix, gMenuCdMix0);
        mix[0] = 128;
        mix[1] = 0;
        mix[2] = 128;
        mix[3] = 0;
    } else {
        register u8 *mono __asm__("$3"); /* FAKE(asm): retain the mono pointer in v1 */
        MIX_POINTER(mono, gMenuCdMix0);
        mono[0] = 127;
        mono[1] = 127;
        mono[2] = 127;
        mono[3] = 127;
    }
    MIX_POINTER(mix, gMenuCdMuted);
    mix[0] = 0;
    mix[1] = 0;
    mix[2] = 0;
    mix[3] = 0;
}
