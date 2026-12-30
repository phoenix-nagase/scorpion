unsigned relocateLoaderFiles(unsigned *file) {
    register unsigned count __asm__("$6") = *file; /* FAKE(asm): preserve register allocation */
    register unsigned *base __asm__("$7") = file; /* FAKE(asm): preserve register allocation */
    int pad; /* FAKE(pad): retain the eight-byte frame. */
    unsigned i;

    file++;
    for (i = 0; i < count; i++, file++) {
        if (*file <= 0x80000000)
            *file = (unsigned)base + *file;
    }
    return count;
}
