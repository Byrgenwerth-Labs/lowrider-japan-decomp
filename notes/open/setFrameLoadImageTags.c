// setFrameLoadImageTags (baselib/r1/ipu.c, 616 bytes): 5 of 154 instructions differ, two places on the stack are exchanged
//
// OPEN: `mby - 1` and `jj * 16`, which the compiler works out in front of the inner loop and keeps on the stack, have each other's place (sp+16,
// sp+20). setLoadImageTags beside it has the same statements and matches. The other way round, `mbx - 1` and `jj * 16` would have to be worked out
// before `mby - 1`, but `jj == mby - 1` is tested first. Tried: the condition as `if`, as `?:` and with its parts exchanged, sums and products with
// their parts exchanged, the loops' limits as `<= mby - 1`, five forms of the last statement: 5 or more in each of 600 combinations.
// With a value in the inner loop that nothing reads, the number of the block, `jj * mbx + ii`, all 154 are the same. But the lines have no room for such
// a statement: they lie exactly as in setLoadImageTags, which matches without. So it only shows that one more value was worked out from `jj` there.
/*
================
setFrameLoadImageTags

Builds the chain that copies a decoded picture onto the screen at dbp, with its corner at draw_x, draw_y. The picture comes in blocks of 16 by 16 pixels,
mb_size bytes each, one row of blocks after the other.
================
*/
static void setFrameLoadImageTags(u_int *tags, void *image, int dbp, int mb_size, int draw_x, int draw_y, int width, int height)
{
    u_int *pp;
    u_int dbw;
    int mbx;
    int mby;
    int ii;
    int jj;
    int eop;

    mbx = width >> 4;
    mby = height >> 4;
    dbw = (pDefaultGC->fb.ww + 63) / 64;

    pp = (u_int *) ((u_int) tags | 0x20000000);
    *pp = 3 | DMATAG_CNT;
    pp += 4;
    setGIFtag(pp, SCE_GIF_PACKED_AD, 1, SCE_GIF_PACKED, 0, 0, 0, 2);
    pp += 4;
    setBITBLTBUF(pp, dbp, dbw, SCE_GS_PSMCT32);
    pp += 4;
    setTRXREG(pp, 16, 16);
    pp += 4;

    for (jj = 0; jj < mby; jj++) {
        for (ii = 0; ii < mbx; ii++) {
            eop = jj == mby - 1 && ii == mbx - 1;
            setDMAscTag(pp, 0, NULL, 0, 1, 0, 4);
            pp += 4;
            setGIFtag(pp, SCE_GIF_PACKED_AD, 1, SCE_GIF_PACKED, 0, 0, 0, 2);
            pp += 4;
            setTRXPOS(pp, 0, draw_x + ii * 16, draw_y + jj * 16);
            pp += 4;
            setTRXDIR(pp, 0);
            pp += 4;
            setGIFtag(pp, 0, 0, SCE_GIF_IMAGE, 0, 0, eop, mb_size / 16);
            pp += 4;
            setDMAscTag(pp, 0, (void *) ((u_int) image & 0x0FFFFFFF), 0, 3, 0, mb_size / 16);
            pp += 4;
            image = (char *) image + mb_size;
        }
    }

    *pp = DMATAG_END;
}
