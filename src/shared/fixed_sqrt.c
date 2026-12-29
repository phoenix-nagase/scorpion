extern int countLeadingBits(int);

extern int normalizedSqrtQ12(int);

int sqrtQ12(int value) {
    int shift, bits, normalized;
    if (!value) {
        return 0;
    }
    bits = 8 - countLeadingBits(value);
    if (bits >= 0) {
        shift = bits >> 1;
        normalized = value >> (shift * 2);
    } else {
        shift = (bits >> 1) + 1;
        normalized = value << -(shift * 2);
    }
    shift -= 6;
    if (shift >= 0) {
        return normalizedSqrtQ12(normalized) << shift;
    }
    return normalizedSqrtQ12(normalized) >> -shift;
}
