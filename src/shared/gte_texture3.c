#include "gte_packet.h"

U *gsColorFT3(U *data, U verts, U *buf, int len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$6","$7");
    START_BATCH(INDEX(5));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        a = in[4]; KEEP(a);
        y = gGsFlag30;
        x = ((signed char *)in)[3]; TWO(y,x);
        y <<= 1; KEEP(y);
        x |= y; KEEP(x);
        a <<= 8; KEEP(a); a >>= 8; KEEP(a);
        x >>= 1; KEEP(x); x <<= 25; KEEP(x);
        x |= a;
        GTE_WRITE(22,x);
        x = in[1]; y = in[2]; z = in[3]; THREE(x,y,z);
        out[3] = x; out[5] = y; out[7] = z; DONE();
        in += 7; KEEP(in);
        INDEX(5);
        CLIP();
        GTE_OP("avsz3");
        GTE_READ(7,bucket);
        GTE_OP("nop");
        LINK_PACKET(7);
        GTE_STORE(22,out,4);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        out += 8; KEEP(out);
    } while (--count);
finish:
    RETURN_PACKET();
}

U *gsUnlitFT3(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(UNLIT(4));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        a = 0x808080; KEEP(a);
        y = gGsFlag30;
        x = ((signed char *)in)[3]; TWO(y,x);
        y <<= 1; KEEP(y);
        x |= y; KEEP(x);
        x <<= 24; KEEP(x); a |= x; KEEP(a);
        x = in[1]; y = in[2]; z = in[3]; THREE(x,y,z);
        out[3] = x; out[5] = y; out[7] = z; DONE();
        out[1] = a; DONE();
        in += 6; KEEP(in);
        UNLIT(4);
        CLIP();
        GTE_OP("avsz3");
        GTE_READ(7,bucket);
        GTE_OP("nop");
        LINK_PACKET(7);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        out += 8; KEEP(out);
    } while (--count);
finish:
    RETURN_PACKET();
}

U *gsLitFT3(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(LIT(4));
    do {
        LOAD_LIT();
        a = 0x808080; KEEP(a);
        y = gGsFlag30;
        x = ((signed char *)in)[3]; TWO(y,x);
        y <<= 1; KEEP(y);
        x |= y; KEEP(x);
        x <<= 24; KEEP(x); a |= x; KEEP(a);
        GTE_WRITE(6,a);
        x = in[1]; y = in[2]; z = in[3]; THREE(x,y,z);
        out[3] = x; out[5] = y; out[7] = z; DONE();
        in += 6; KEEP(in);
        LIT(4);
        CLIP();
        GTE_OP("avsz3");
        GTE_VERTEX(old);
        GTE_READ(7,bucket);
        GTE_OP("nop");
        GTE_OP("nccs");
        LINK_PACKET(7);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GTE_STORE(22,out,4);
        out += 8; KEEP(out);
    } while (--count);
finish:
    RETURN_PACKET();
}

U *gsFogFT3(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(LIT(4));
    do {
        LOAD_LIT();
        a = 0x808080; KEEP(a);
        y = gGsFlag30;
        x = ((signed char *)in)[3]; TWO(y,x);
        y <<= 1; KEEP(y);
        x |= y; KEEP(x);
        x <<= 24; KEEP(x); a |= x; KEEP(a);
        GTE_WRITE(6,a);
        x = in[1]; y = in[2]; z = in[3]; THREE(x,y,z);
        out[3] = x; out[5] = y; out[7] = z; DONE();
        in += 6; KEEP(in);
        LIT(4);
        CLIP();
        GTE_OP("avsz3");
        GTE_VERTEX(old);
        GTE_READ(7,bucket);
        GTE_OP("nop");
        GTE_OP("ncds");
        LINK_PACKET(7);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GTE_STORE(22,out,4);
        out += 8; KEEP(out);
    } while (--count);
finish:
    RETURN_PACKET();
}

U *gsColorGT3(U *data, U verts, U *buf, int len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$6","$7");
    START_BATCH(INDEX(7));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        y = gGsFlag30;
        x = ((signed char *)in)[3]; TWO(y,x);
        y <<= 1; KEEP(y);
        x |= y; KEEP(x);
        y = in[4]; KEEP(y);
        x >>= 1; KEEP(x); x <<= 25; KEEP(x);
        y <<= 8; KEEP(y); y >>= 8; KEEP(y);
        x |= y;
        GTE_WRITE(20,x);
        GTE_LOAD(21,in,20); GTE_LOAD(22,in,24);
        x = in[1]; y = in[2]; z = in[3]; THREE(x,y,z);
        out[3] = x; out[6] = y; out[9] = z; DONE();
        in += 9; KEEP(in);
        INDEX(7);
        CLIP();
        GTE_OP("avsz3");
        GTE_READ(7,bucket);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,20);
        GTE_STORE(14,out,32);
        GTE_STORE(20,out,4);
        GTE_STORE(21,out,16);
        GTE_STORE(22,out,28);
        LINK_PACKET(9);
        out += 10; KEEP(out);
    } while (--count);
finish:
    RETURN_PACKET();
}

U *gsUnlitGT3(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(GOURAUD(4));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        GTE_LOAD(20,in,4); GTE_LOAD(21,in,8); GTE_LOAD(22,in,12);
        x = ((signed char *)in)[3]; y = gGsFlag30; TWO(x,y);
        x &= 2; KEEP(x); y <<= 1; KEEP(y);
        x = y | x; KEEP(x);
        x <<= 24; KEEP(x);
        b = 0x25808080; KEEP(b); b |= x; KEEP(b);
        out[1] = b; DONE();
        in += 7; KEEP(in);
        GOURAUD(4);
        CLIP();
        GTE_OP("avsz3");
        GTE_READ(7,bucket);
        GTE_STORE(20,out,12);
        GTE_STORE(21,out,20);
        GTE_STORE(22,out,28);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        LINK_PACKET(7);
        out += 8; KEEP(out);
    } while (--count);
finish:
    RETURN_PACKET();
}
