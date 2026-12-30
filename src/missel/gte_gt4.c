#include "../shared/gte_packet.h"

U *gsColorGT4(U *data, U verts, U *buf, int len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$6","$7");
    START_BATCH(INDEX(9));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        old = ((unsigned short *)in)[21];
        in += 11; KEEP(in);
        old <<= 3; KEEP(old); old += verts; KEEP(old);
        INDEX(9);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("nclip");
        GTE_VERTEX(old);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,20);
        GTE_STORE(14,out,32);
        GTE_RUN("rtps");
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("avsz4");
        GTE_READ(7,bucket);
        GTE_STORE(14,out,44);
        LINK_PACKET(12);
advance:
        out += 26; KEEP(out);
    } while (--count);
finish:
    KEEP(in);
    ret = in; KEEP(ret);
    return ret;
}

U *gsUnlitGT4(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(GOURAUD(5));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        old = ((unsigned short *)in)[17];
        in += 9; KEEP(in);
        old <<= 3; KEEP(old); old += verts; KEEP(old);
        GOURAUD(5);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("nclip");
        GTE_VERTEX(old);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,20);
        GTE_STORE(14,out,32);
        GTE_RUN("rtps");
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("avsz4");
        GTE_READ(7,bucket);
        GTE_OP("nop");
        LINK_PACKET(12);
        GTE_STORE(14,out,44);
advance:
        out += 26; KEEP(out);
    } while (--count);
finish:
    KEEP(in);
    ret = in; KEEP(ret);
    return ret;
}
