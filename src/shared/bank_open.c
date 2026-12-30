typedef struct {
    unsigned magic;
    int version;
    unsigned reserved[2];
    unsigned short attributes, programs, tones, samples;
    unsigned char volume, pan, tail[6];
} BankHeader;

typedef struct {
    unsigned char tones, pad[7];
    int index;
    unsigned short even, odd;
} BankProgram;

extern int isSpuTransferActive(void), SpuMalloc(int);
extern void setSpuTransferActive(int);
extern unsigned char gBankStatus[];
extern unsigned short gOpenBankCount;
extern short gProgramLimit;
extern void *gBankHeaders[], *gBankPrograms[], *gBankTones[], *gBankBodies[];
extern unsigned gBankAddresses[], gBankSizes[];

short openSoundBank(void *data, short requested, short fixed, unsigned base) {
    register unsigned prefix __asm__("$3"); /* FAKE(asm): hold the VAB prefix in v1 */
    unsigned sizes[256];
    int i;
    short bank = 16;
    unsigned char *cursor;
    BankHeader *header;
    BankProgram *program;
    unsigned char last;
    unsigned size, address;
    register short id __asm__("$19") = requested; /* FAKE(asm): retain the original slot in s3 */

    if (isSpuTransferActive() == 1) return -1;
    setSpuTransferActive(1);
    if (requested >= 16) {
        setSpuTransferActive(0);
        return -1;
    }
    if (requested == -1) {
        for (i = 0; i < 16; i++) {
            if (!gBankStatus[i]) {
                gBankStatus[i] = 1;
                bank = i;
                gOpenBankCount++;
                break;
            }
        }
    } else if (!gBankStatus[requested]) {
        gBankStatus[requested] = 1;
        bank = id;
        gOpenBankCount++;
    }

    cursor = data;
    /* FAKE(goto): later failures share the cleanup path */
    if (bank >= 16) goto invalid;
    gBankHeaders[bank] = cursor;
    prefix = 0x560000;
    __asm__("" : "=r"(cursor) : "0"(cursor)); /* FAKE(asm): separate the moving cursor from the header */
    header = (BankHeader *)data;
    cursor += sizeof(BankHeader);
    if ((header->magic >> 8) != (prefix | 0x4142)) goto invalid;
    if ((header->magic & 255) == 0x70 && header->version >= 5)
        gProgramLimit = 128;
    else
        gProgramLimit = 64;
    if (header->programs > gProgramLimit) goto invalid;

    gBankPrograms[bank] = cursor;
    program = (BankProgram *)cursor;
    cursor += gProgramLimit * 16;
    size = 0;
    for (i = 0; i < gProgramLimit; i++) {
        program[i].index = size;
        if (program[i].tones) size++;
    }

    gBankTones[bank] = cursor;
    cursor += header->programs * 512;
    last = header->samples;
    size = 0;
    for (i = 0; i < 256; i++) {
        if (i <= last) {
            unsigned sample = *(unsigned short *)cursor;
            if (header->version >= 5) sizes[i] = sample << 3;
            else sizes[i] = sample << 2;

            size += sizes[i];
        }
        cursor += 2;
    }
    gBankBodies[bank] = cursor;

    address = base;
    if (!fixed) {
        address = SpuMalloc(size);
        if (address != -1) goto check;
        __asm__(""); /* FAKE(asm): keep the out-of-line allocation failure jump */
        goto invalid;
    }
check:
    if (address + size <= 0x80000) goto ready;
invalid:
    /* The original cleanup uses the requested slot even for automatic selection (-1). */
    {
        register int bad __asm__("$2") = id; /* FAKE(asm): sign-extend the failed slot in v0 */
        gBankStatus[bad] = 0;
    }
    setSpuTransferActive(0);
    gOpenBankCount--;
    return -1;
ready:
    size = 0;
    gBankAddresses[bank] = address;
    for (i = 0; i <= last; i++) {
        size += sizes[i];
        if (!(i & 1)) program[i / 2].even = (address + size) >> 3;
        else program[i / 2].odd = (address + size) >> 3;
    }
    gBankSizes[bank] = size;
    gBankStatus[bank] = 2;
    return bank;
}
