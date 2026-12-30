#include "gte_packet.h"

U *gsColorFT4(U *data, U verts, U *buf, int len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$6","$7");
    START_BATCH(INDEX(6));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        a = in[5]; KEEP(a);
        b = ((unsigned short *)in)[15]; KEEP(b);
        y = gGsFlag30;
        x = ((signed char *)in)[3]; TWO(y,x);
        y <<= 1; KEEP(y);
        x |= y; KEEP(x);
        a <<= 8; KEEP(a); a >>= 8; KEEP(a);
        x >>= 1; KEEP(x); x <<= 25; KEEP(x);
        a |= x; KEEP(a);
        out[1] = a; DONE();
        in += 8; KEEP(in);
        b <<= 3; KEEP(b); b += verts; KEEP(b);
        INDEX(6);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) continue;
        GTE_OP("nclip");
        GTE_VERTEX(b);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) continue;
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GTE_RUN("rtps");
        a = (U)(in - 8); KEEP(a);
        b = ((U *)a)[1]; bucket = ((U *)a)[2]; TWO(b,bucket);
        out[3] = b; out[5] = bucket; DONE();
        b = ((U *)a)[3]; bucket = ((U *)a)[4]; TWO(b,bucket);
        out[7] = b; out[9] = bucket; DONE();
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) continue;
        GTE_OP("avsz4");
        GTE_READ(7,bucket);
        GTE_STORE(14,out,32);
        LINK_PACKET(9);
        out += 10; KEEP(out);
    } while (--count);
finish:
    RETURN_PACKET();
}

U *gsUnlitFT4(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(UNLIT(5));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        b = ((unsigned short *)in)[14];
        in += 8; KEEP(in);
        b <<= 3; KEEP(b); b += verts; KEEP(b);
        UNLIT(5);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) continue;
        GTE_OP("nclip");
        GTE_VERTEX(b);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) continue;
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GTE_RUN("rtps");
        a = (U)(in - 8); KEEP(a);
        b = ((U *)a)[1]; bucket = ((U *)a)[2]; TWO(b,bucket);
        out[3] = b; out[5] = bucket; DONE();
        b = ((U *)a)[3]; bucket = ((U *)a)[4]; TWO(b,bucket);
        out[7] = b; out[9] = bucket; DONE();
        bucket = gGsFlag30;
        b = ((signed char *)a)[3]; TWO(bucket,b);
        bucket <<= 1; KEEP(bucket);
        b |= bucket; KEEP(b);
        b <<= 24; KEEP(b);
        bucket = 0x808080; KEEP(bucket);
        b |= bucket; KEEP(b);
        out[1] = b; DONE();
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) continue;
        GTE_OP("avsz4");
        GTE_READ(7,bucket);
        GTE_STORE(14,out,32);
        LINK_PACKET(9);
        out += 10; KEEP(out);
    } while (--count);
finish:
    RETURN_PACKET();
}

U *gsLitFT4(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(LIT(5));
    do {
        LOAD_LIT_VERTICES();
        bucket = gGsFlag30;
        b = ((signed char *)in)[3]; TWO(bucket,b);
        bucket <<= 1; KEEP(bucket);
        b |= bucket; KEEP(b);
        b <<= 24; KEEP(b);
        bucket = 0x808080; KEEP(bucket);
        b |= bucket; KEEP(b);
        GTE_WRITE(6,b);
        LOW_VERTEX(old,x,normals);
        b = ((unsigned short *)in)[14];
        in += 8; KEEP(in);
        b <<= 3; KEEP(b); b += verts; KEEP(b);
        LIT(5);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) continue;
        GTE_OP("nclip");
        GTE_VERTEX(b);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) continue;
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GTE_RUN("rtps");
        a = (U)(in - 8); KEEP(a);
        b = ((U *)a)[1]; bucket = ((U *)a)[2]; TWO(b,bucket);
        out[3] = b; out[5] = bucket; DONE();
        b = ((U *)a)[3]; bucket = ((U *)a)[4]; TWO(b,bucket);
        out[7] = b; out[9] = bucket; DONE();
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) continue;
        GTE_OP("avsz4");
        GTE_VERTEX(old);
        GTE_READ(7,bucket);
        GTE_OP("nop");
        GTE_OP("nccs");
        LINK_PACKET(9);
        GTE_STORE(14,out,32);
        GTE_STORE(22,out,4);
        out += 10; KEEP(out);
    } while (--count);
finish:
    RETURN_PACKET();
}

U *gsFogFT4(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(LIT(5));
    do {
        LOAD_LIT_VERTICES();
        bucket = gGsFlag30;
        b = ((signed char *)in)[3]; TWO(bucket,b);
        bucket <<= 1; KEEP(bucket);
        b |= bucket; KEEP(b);
        b <<= 24; KEEP(b);
        bucket = 0x808080; KEEP(bucket);
        b |= bucket; KEEP(b);
        GTE_WRITE(6,b);
        LOW_VERTEX(old,x,normals);
        b = ((unsigned short *)in)[14];
        in += 8; KEEP(in);
        b <<= 3; KEEP(b); b += verts; KEEP(b);
        LIT(5);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) continue;
        GTE_OP("nclip");
        GTE_VERTEX(b);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) continue;
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GTE_RUN("rtps");
        a = (U)(in - 8); KEEP(a);
        b = ((U *)a)[1]; bucket = ((U *)a)[2]; TWO(b,bucket);
        out[3] = b; out[5] = bucket; DONE();
        b = ((U *)a)[3]; bucket = ((U *)a)[4]; TWO(b,bucket);
        out[7] = b; out[9] = bucket; DONE();
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) continue;
        GTE_OP("avsz4");
        GTE_VERTEX(old);
        GTE_READ(7,bucket);
        GTE_OP("nop");
        GTE_OP("ncds");
        LINK_PACKET(9);
        GTE_STORE(14,out,32);
        GTE_STORE(22,out,4);
        out += 10; KEEP(out);
    } while (--count);
finish:
    RETURN_PACKET();
}
