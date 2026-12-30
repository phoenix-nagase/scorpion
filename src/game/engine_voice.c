#include "types.h"

extern short gFlightBank;
extern int gEngineVoice;
extern int playProgramVoice(int, int, int, int); /* PROTO: the last three arguments occupy outgoing stack slots */

void startEngineVoice(void) {
    volatile int args[3]; /* FAKE(volatile): write the outgoing arguments at sp + 16 */
    /* FAKE(asm): preserve the original register allocation */
    register int bank __asm__("$4");
    register int channel __asm__("$5");

    args[0] = 106;
    args[1] = 0;
    args[2] = 0;
    channel = 1;
    __asm__("" : "=r"(channel) : "0"(channel)); /* FAKE(asm): preserve load and argument order */
    bank = gFlightBank;
    gEngineVoice = playProgramVoice(bank, channel, 4, 53);
}
