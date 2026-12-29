/* PROTO: this caller also supplies two envelope words. */
extern void startNoiseVoice(unsigned short, unsigned short, int, int);

void playDefaultNoise(unsigned short left, unsigned short right) {
    startNoiseVoice(left, right, 0x80FF, 0x5FC8);
}
