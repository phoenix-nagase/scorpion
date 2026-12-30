#include "voice_request.h"
#include "voice.h"
#include "sequence.h"

extern int selectSoundProgram(short, short);
extern unsigned short calculateVoicePitch(unsigned short, unsigned short);
extern unsigned char gProgramIndex;
extern SequenceTone *gSoundTones;

int bendSequenceNote(int id, int ib, int ip, int input) {
    /* FAKE(asm): retain the raw arguments across program selection. */
    register int b __asm__("$2") = ib;
    register int value __asm__("$16") = input;
    register int sequence __asm__("$20");
    register int bank __asm__("$23");
    register int program __asm__("$22");
    unsigned char i;
    int count;
    short bend;
    unsigned short index, fine;
    /* FAKE(asm): match pitch arithmetic temporaries. */
    register int note __asm__("$5");
    register int amount __asm__("$4");
    register int tmp __asm__("$3");
    register int a0 __asm__("$4");
    register int a1 __asm__("$5");
    __asm__("" : : "r"(value), "r"(b));
    sequence = id;
    a0 = (short)b;
    a1 = (short)ip;
    __asm__("" : : "r"(a0),"r"(a1)); /* FAKE(asm): narrow the selection arguments first. */
    bank = b;
    program = ip;
    selectSoundProgram(a0, a1);
    i = 0;
    count = 0;
    gVoiceRequest.seq = sequence & 255;
    bend = (unsigned short)value - 64;
    for (; i < gVoiceCount; i++) {
        if (gVoiceChannels[i].sequence == (short)sequence && gVoiceChannels[i].bank == (short)bank &&
            gVoiceChannels[i].program == (short)program) {
            /* FAKE(asm): preserve channel load registers. */
            register int pi __asm__("$2") = gProgramIndex;
            register int sample __asm__("$3");
            __asm__("" : : "r"(pi)); /* FAKE(asm): load the program index before the channel fields. */
            sample = (unsigned short)gVoiceChannels[i].sample;
            note = (unsigned short)gVoiceChannels[i].note;
            index = sample + pi * 16;
            if (bend > 0) {
                amount = bend * gSoundTones[index].bendMax;
                note += amount / 63;
                amount %= 63;
                fine = amount * 2;
            } else if (bend < 0) {
                int negative = bend * gSoundTones[index].bendMin;
                tmp = note + negative / 64;
                note = tmp - 1;
                fine = (negative % 64) * 2 + 127;
            } else {
                fine = 0;
            }

            gVoiceRequest.tone = gVoiceChannels[i].sample;
            gVoiceRequest.voice = i;
            gVoiceShadow[i].pitch = calculateVoicePitch(note, fine);
            gVoiceDirty[i] |= 4;
            count++;
        }
        /* FAKE(asm): keep the short comparisons inside the loop. */
        __asm__ volatile("" : "=r"(sequence),"=r"(bank),"=r"(program) : "0"(sequence),"1"(bank),"2"(program));
    }
    return count;
}
