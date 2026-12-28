// sprite.c -- sprites on the screen and in the scene: lists by texture and depth, and the packets that draw them

#include "common.h"

static void Sprt3D_draw(void);

static int sprite_fid = 0;
int iSpriteDraw;
StSprt3D *spr3D_Root;
StSeed tSeed;
StSeed tSeedAlphaAdd;
StSeed tSeedAlphaDec;
StSeed tSeedAlpha;
StSeed tSeedFB3;
static int spr_max_cnt;

/*
================
EntrySeed_init

Allocates what a list of up to seed_num groups of sprites needs: the first sprite of each, and for each of two frames the settings of the groups and
the chain that draws them
================
*/
void EntrySeed_init(StSeed *seed, int seed_num)
{
    void *ptr;
    int dma_size;

    dma_size = seed_num * 32 + 16;

    seed->seed_max = seed_num;
    seed->entry = 0;
    seed->seeds = 0;

    ptr = Qalloc(seed_num * (4 + 128 * 2) + dma_size * 2);
    seed->ptSeed = ptr;
    seed->env_buff[0] = (char *) ptr + seed_num * 4;
    seed->env_buff[1] = (char *) ptr + seed_num * 4 + seed_num * 128;
    seed->dma[0] = (char *) ptr + seed_num * 4 + seed_num * 128 * 2;
    seed->dma[1] = (char *) ptr + seed_num * 4 + seed_num * 128 * 2 + dma_size;

    sprite_fid = 0;
}

/*
================
EntrySeed_sys_destroy

Frees the memory allocated by EntrySeed_init()
================
*/
void EntrySeed_sys_destroy(StSeed *seed)
{
    Qfree(seed->ptSeed);
    seed->ptSeed = NULL;
}

/*
================
EntrySeed_clear

Empties a list for the next frame, and counts the sprites from 0 again
================
*/
void EntrySeed_clear(StSeed *seed)
{
    spr_max_cnt = 0;
    seed->entry = 0;
    seed->seeds = 0;
}

/*
================
EntrySeed_newSeed

Starts a group with the sprite spr at the place ii: writes the packet with its texture, alpha test and blending, and links it into the chain.
Does nothing when the list is full.
================
*/
void EntrySeed_newSeed(StSeed *seed, int ii, StSprite *spr)
{
    StGsAD env;
    QWdata *qDma = seed->dma[sprite_fid];
    long prim;

    if (seed->seeds >= seed->seed_max) {
        return;
    }

    seed->ptSeed[ii] = spr;
    seed->seeds++;

    GsAD_open(&env, (char *) seed->env_buff[sprite_fid] + ii * 128);
    GsAD_addEnv(&env, SCE_GS_CLAMP_1, SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0));
    // the flags of a sprite: 0x01 has a texture, 0x02 is blended, 0x04 subtracted, 0x08 added, 0x10 has no alpha test
    if (spr->flag & 0x10) {
        GsAD_addEnv(&env, SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 7, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL));
    } else {
        GsAD_addEnv(&env, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL));
    }
    GsAD_addEnv(&env, SCE_GS_TEXA, SCE_GS_SET_TEXA(64, 1, 128));
    prim = SCE_GS_SET_PRIM(4, 1, 0, 0, 0, 0, 1, 0, 0);
    if (spr->flag & 0x1) {
        prim = SCE_GS_SET_PRIM(4, 1, 1, 0, 0, 0, 1, 0, 0);
        GsAD_addEnv(&env, SCE_GS_TEX0_1, Image_getTEX0(Image_getImage(spr->grp_tex >> 16, spr->tex)));
    }
    if (spr->flag & 0x2) {
        GsAD_addEnv(&env, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0));
        prim |= SCE_GS_SET_PRIM(0, 0, 0, 0, 1, 0, 0, 0, 0);
    } else if (spr->flag & 0x4) {
        GsAD_addEnv(&env, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(2, 0, 0, 1, 0));
        prim |= SCE_GS_SET_PRIM(0, 0, 0, 0, 1, 0, 0, 0, 0);
    } else if (spr->flag & 0x8) {
        GsAD_addEnv(&env, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 2, 0, 1, 0));
        prim |= SCE_GS_SET_PRIM(0, 0, 0, 0, 1, 0, 0, 0, 0);
    }
    GsAD_addEnv(&env, SCE_GS_PRMODECONT, SCE_GS_SET_PRMODECONT(1));
    GsAD_addEnv(&env, SCE_GS_PRIM, prim);
    GsAD_close(&env);

    qDma += ii * 2;
    qDma->ui32[0] = (env.num + 1) | DMATAG_REF;
    qDma->ui32[1] = (u_int) env.buff;
    qDma->ui32[2] = SCE_VIF1_SET_FLUSHA(0);
    qDma->ui32[3] = SCE_VIF1_SET_DIRECT(env.num + 1, 0);
}

/*
================
Sprite_entryZSort

Enters a transparent sprite for this frame, sorted by its depth: into the list of those that are added, subtracted or blended, as its flags say.
Does nothing when the memory for sprites is full.
================
*/
void Sprite_entryZSort(StSprite *pSpr)
{
    StSeed *pSeed;

    if ((Mem_getSpriteBuffSize() - 256) / 112 < spr_max_cnt) {    // 112 bytes draw a sprite: a tag and twelve registers
        return;
    }

    spr_max_cnt++;
    if (pSpr->flag & 0x8) {
        pSeed = &tSeedAlphaAdd;
    } else if (pSpr->flag & 0x4) {
        pSeed = &tSeedAlphaDec;
    } else {
        pSeed = &tSeedAlpha;
        pSpr->flag |= 0x2;
    }

    Sprite_entryZSortCore(pSeed, pSpr);
}

/*
================
Sprite_entryZSortCore

Enters a sprite into the group of its texture, sorted by zz, the smallest first, or into a new group. A list takes 8192 sprites; more are left out.
================
*/
void Sprite_entryZSortCore(StSeed *seed, StSprite *pSpr)
{
    int ii;
    StSprite *zlink;
    StSprite *oya;
    u_int zz;

    if (seed->entry >= 8192) {
        return;
    }

    seed->entry++;
    pSpr->next = NULL;
    zz = pSpr->zz;
    for (ii = 0; ii < seed->seeds; ii++) {
        if (seed->ptSeed[ii]->grp_tex == pSpr->grp_tex) {
            oya = NULL;
            zlink = seed->ptSeed[ii];
            while (1) {
                if (zz < zlink->zz) {
                    if (!oya) {
                        pSpr->next = seed->ptSeed[ii];
                        seed->ptSeed[ii] = pSpr;
                        return;
                    }
                    pSpr->next = oya->next;
                    oya->next = pSpr;
                    return;
                }
                if (!zlink->next) {
                    zlink->next = pSpr;
                    pSpr->next = NULL;
                    return;
                }
                oya = zlink;
                zlink = zlink->next;
            }
        }
    }

    EntrySeed_newSeed(seed, ii, pSpr);
}

/*
================
Sprite_entryFB3

Enters a sprite into the list that is drawn last, and only while bit 2 of the framework's flags is set. Within a texture it is sorted by zz.
================
*/
void Sprite_entryFB3(StSprite *pSpr)
{
    int ii;
    StSprite *zlink;
    StSprite *oya;
    u_int zz;

    tSeedFB3.entry++;
    pSpr->next = NULL;
    zz = pSpr->zz;
    for (ii = 0; ii < tSeedFB3.seeds; ii++) {
        if (tSeedFB3.ptSeed[ii]->grp_tex == pSpr->grp_tex) {
            oya = NULL;
            zlink = tSeedFB3.ptSeed[ii];
            do {
                if (zz < zlink->zz) {
                    if (!oya) {
                        pSpr->next = tSeedFB3.ptSeed[ii];
                        tSeedFB3.ptSeed[ii] = pSpr;
                        return;
                    } else {
                        pSpr->next = oya->next;
                        oya->next = pSpr;
                        return;
                    }
                } else {
                    oya = zlink;
                }
                zlink = oya->next;
            } while (zlink);
            oya->next = pSpr;
            return;
        }
    }

    tSeedFB3.ptSeed[ii] = pSpr;
    EntrySeed_newSeed(&tSeedFB3, ii, pSpr);
}

/*
================
Sprite_entry

Enters an opaque sprite for this frame, in front of the others with its texture. Does nothing when the memory for sprites is full.
================
*/
void Sprite_entry(StSprite *pSpr)
{
    int ii;

    if ((Mem_getSpriteBuffSize() - 256) / 112 < spr_max_cnt) {
        return;
    }

    spr_max_cnt++;
    tSeed.entry++;
    pSpr->next = NULL;
    for (ii = 0; ii < tSeed.seeds; ii++) {
        if (tSeed.ptSeed[ii]->grp_tex == pSpr->grp_tex) {
            pSpr->next = tSeed.ptSeed[ii];
            tSeed.ptSeed[ii] = pSpr;
            return;
        }
    }

    EntrySeed_newSeed(&tSeed, ii, pSpr);
}

/*
================
EntrySeed_makeReglist

Writes the packets that draw all sprites of a list into buff and links them into the list's chain. Returns the address behind the last one.
================
*/
void *EntrySeed_makeReglist(StSeed *seed, void *buff)
{
    QWdata *qptr = buff;
    QWdata *spr_buf;
    QWdata *qDma = seed->dma[sprite_fid];
    int ii;
    int prim_size;
    StSprite *seedSpr;
    GsRegster *greg;
    int jj;

    for (ii = 0; ii < seed->seeds; ii++) {
        seedSpr = seed->ptSeed[ii];
        prim_size = 0;
        spr_buf = qptr;

        while (1) {
            qptr->ul128 = 0;
            qptr->ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_REGLIST, 12);
            qptr->ul64[1] = 0x413413C13C13UL;    // UV, RGBAQ and XYZF3 twice, then UV, RGBAQ and XYZF2 twice
            greg = (GsRegster *) (qptr + 1);
            for (jj = 0; jj < 4; jj++) {
                greg->ui32[0] = seedSpr->uv[jj].ui32;
                greg++;
                greg->ul64 = seedSpr->rgba[jj].ul64;
                greg++;
                greg->ul64 = seedSpr->xy[jj].ul64;
                greg++;
            }
            prim_size += 7;
            if (!seedSpr->next) {
                qptr->ul64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_REGLIST, 12);
                qptr = (QWdata *) greg;
                break;
            }
            qptr = (QWdata *) greg;
            seedSpr = seedSpr->next;
        }
        qDma++;
        qDma->ui32[0] = prim_size | DMATAG_REF;
        qDma->ui32[1] = (u_int) spr_buf;
        qDma->ui32[2] = SCE_VIF1_SET_FLUSHA(0);
        qDma->ui32[3] = SCE_VIF1_SET_DIRECT(prim_size, 0);
        qDma++;
    }

    qDma->ui32[0] = DMATAG_RET;
    qDma->ui32[1] = 0;
    qDma->ul64[1] = 0;
    return qptr;
}

/*
================
Sprite_sys_init

Sets up the five lists: entry_max groups of opaque sprites, alpha_entry_max of each kind of transparent ones, and tri_entry_max for Sprite_entryFB3()
================
*/
void Sprite_sys_init(int entry_max, int alpha_entry_max, int tri_entry_max)
{
    EntrySeed_init(&tSeed, entry_max);
    EntrySeed_init(&tSeedAlphaDec, alpha_entry_max);
    EntrySeed_init(&tSeedAlphaAdd, alpha_entry_max);
    EntrySeed_init(&tSeedAlpha, alpha_entry_max);
    EntrySeed_init(&tSeedFB3, tri_entry_max);
    spr3D_Root = NULL;
}

/*
================
Sprite_sys_destroy

Frees the five lists
================
*/
void Sprite_sys_destroy(void)
{
    EntrySeed_sys_destroy(&tSeed);
    EntrySeed_sys_destroy(&tSeedAlphaDec);
    EntrySeed_sys_destroy(&tSeedAlphaAdd);
    EntrySeed_sys_destroy(&tSeedAlpha);
    EntrySeed_sys_destroy(&tSeedFB3);
    spr3D_Root = NULL;
}

/*
================
Sprite_clearDraw

Takes out all sprites that were entered for this frame
================
*/
void Sprite_clearDraw(void)
{
    EntrySeed_clear(&tSeedFB3);
    EntrySeed_clear(&tSeedAlphaDec);
    EntrySeed_clear(&tSeedAlphaAdd);
    EntrySeed_clear(&tSeedAlpha);
    EntrySeed_clear(&tSeed);
    spr3D_Root = NULL;
}

StSeed *seed_array[4] = { &tSeed, &tSeedAlpha, &tSeedAlphaAdd, &tSeedAlphaDec };

/*
================
Sprite_draw

Draws all sprites that were entered for this frame, the opaque ones first, and empties the lists. While bit 2 of the framework's flags is set, it also
draws those of Sprite_entryFB3() and copies the picture to the third buffer in every eighth frame.
================
*/
void Sprite_draw(void)
{
    int ii;
    QWdata *qptr;
    StSeed *pSeed;

    qptr = Mem_getSpriteBuff(sprite_fid);
    Vif1_Tex1LinearOFF();
    Vif1_Tex1RepeatOFF();
    Sprt3D_draw();

    for (ii = 0; ii < 4; ii++) {
        pSeed = seed_array[ii];
        if (pSeed->seeds != 0) {
            qptr = EntrySeed_makeReglist(pSeed, qptr);
            Vif1_entryDmaCall(pSeed->dma[sprite_fid]);
            EntrySeed_clear(pSeed);
        }
    }

    if (pDefaultGC->fw.flag & 0x4) {
        pSeed = &tSeedFB3;
        if (pSeed->seeds != 0) {
            EntrySeed_makeReglist(pSeed, qptr);
            Vif1_entryDmaCall(pSeed->dma[sprite_fid]);
            EntrySeed_clear(pSeed);
        }
        if ((pDefaultGC->fw.counter & 0x7) == 7) {
            Vif1_copyFB2TriBuff();
        }
    }

    sprite_fid ^= 1;
}

/*
================
Sprite_setZ

Sets a sprite's depth, for the sorting and for its four corners
================
*/
void Sprite_setZ(StSprite *pSpr, int zz)
{
    pSpr->zz = zz;
    pSpr->xy[0].ui32[1] = pSpr->xy[1].ui32[1] = pSpr->xy[2].ui32[1] = pSpr->xy[3].ui32[1] = zz;
}

/*
================
Sprite_setRect

Puts a sprite's corners around the rectangle at (xx, yy) of the size ww by hh, and gives them its depth. yy counts the lines of a field, hh those of
a whole picture.
================
*/
void Sprite_setRect(StSprite *pSpr, int xx, int yy, int ww, int hh)
{
    xx += pDefaultGC->fw.ofs_x;
    yy += pDefaultGC->fw.ofs_y;
    xx *= 16;
    yy *= 16;
    ww *= 16;
    hh *= 8;

    pSpr->xy[0].ui32[1] = pSpr->xy[1].ui32[1] = pSpr->xy[2].ui32[1] = pSpr->xy[3].ui32[1] = pSpr->zz;

    pSpr->xy[0].us16[0] = xx;
    pSpr->xy[0].us16[1] = yy;
    pSpr->xy[1].us16[0] = xx + ww;
    pSpr->xy[1].us16[1] = yy;
    pSpr->xy[2].us16[0] = xx;
    pSpr->xy[2].us16[1] = yy + hh;
    pSpr->xy[3].us16[0] = xx + ww;
    pSpr->xy[3].us16[1] = yy + hh;
}

/*
================
Sprite_setXY

Puts one corner of a sprite at a place on the screen: 0 upper left, 1 upper right, 2 lower left, 3 lower right
================
*/
void Sprite_setXY(StSprite *pSpr, int xx, int yy, int vert_id)
{
    xx += pDefaultGC->fw.ofs_x;
    yy += pDefaultGC->fw.ofs_y;
    xx *= 16;
    yy *= 16;

    pSpr->xy[vert_id].us16[0] = xx;
    pSpr->xy[vert_id].us16[1] = yy;
}

/*
================
Sprite_setRGBA

Sets the colour of a sprite's four corners. 128 leaves the texture as it is
================
*/
void Sprite_setRGBA(StSprite *pSpr, int rr, int gg, int bb, int aa)
{
    GsRegster greg;

    greg.uc8[0] = rr;
    greg.uc8[1] = gg;
    greg.uc8[2] = bb;
    greg.uc8[3] = aa;

    pSpr->rgba[0].ui32[0] = greg.ui32[0];
    pSpr->rgba[1].ui32[0] = greg.ui32[0];
    pSpr->rgba[2].ui32[0] = greg.ui32[0];
    pSpr->rgba[3].ui32[0] = greg.ui32[0];
}

/*
================
Sprite_setVertCol

Sets the colour of one of a sprite's corners
================
*/
void Sprite_setVertCol(StSprite *pSpr, int rr, int gg, int bb, int aa, int vert)
{
    GsRegster greg;

    greg.uc8[0] = rr;
    greg.uc8[1] = gg;
    greg.uc8[2] = bb;
    greg.uc8[3] = aa;

    pSpr->rgba[vert].ui32[0] = greg.ui32[0];
}

/*
================
Sprite_setAlpha

Sets the alpha of a sprite's four corners, and leaves their colours
================
*/
void Sprite_setAlpha(StSprite *pSpr, int a1)
{
    pSpr->rgba[0].uc8[3] = a1;
    pSpr->rgba[1].uc8[3] = a1;
    pSpr->rgba[2].uc8[3] = a1;
    pSpr->rgba[3].uc8[3] = a1;
}

/*
================
Sprite_setAlpha4

Sets the alpha of each of a sprite's four corners, and leaves their colours
================
*/
void Sprite_setAlpha4(StSprite *pSpr, int a1, int a2, int a3, int a4)
{
    pSpr->rgba[0].uc8[3] = a1;
    pSpr->rgba[1].uc8[3] = a2;
    pSpr->rgba[2].uc8[3] = a3;
    pSpr->rgba[3].uc8[3] = a4;
}

/*
================
Sprite_setUV_Ez

Shows the whole texture on a sprite
================
*/
void Sprite_setUV_Ez(StSprite *pSpr)
{
    int ww;
    int hh;
    StImage *ptImage;

    ptImage = Image_getImage(pSpr->grp_tex >> 16, pSpr->tex);

    ww = Image_getW(ptImage) << 4;
    hh = Image_getH(ptImage) << 4;

    pSpr->uv[0].ui32 = 0;
    pSpr->uv[1].us16[0] = ww;
    pSpr->uv[1].us16[1] = 0;
    pSpr->uv[2].us16[0] = 0;
    pSpr->uv[2].us16[1] = hh;
    pSpr->uv[3].us16[0] = ww;
    pSpr->uv[3].us16[1] = hh;
}

/*
================
Sprite_setUV

Shows the part of the texture from (su, sv) to (eu, ev) on a sprite, in its pixels
================
*/
void Sprite_setUV(StSprite *pSpr, int su, int sv, int eu, int ev)
{
    su *= 16;
    sv *= 16;
    eu *= 16;
    ev *= 16;

    pSpr->uv[0].us16[0] = su;
    pSpr->uv[0].us16[1] = sv;
    pSpr->uv[1].us16[0] = eu;
    pSpr->uv[1].us16[1] = sv;
    pSpr->uv[2].us16[0] = su;
    pSpr->uv[2].us16[1] = ev;
    pSpr->uv[3].us16[0] = eu;
    pSpr->uv[3].us16[1] = ev;
}

/*
================
Sprite_revUV

Turns the texture of a sprite upside down when flag is 1, otherwise swaps left and right
================
*/
void Sprite_revUV(StSprite *pSpr, int flag)
{
    u_short val;

    if (flag == 1) {
        val = pSpr->uv[0].us16[1];
        pSpr->uv[0].us16[1] = pSpr->uv[2].us16[1];
        pSpr->uv[2].us16[1] = val;

        val = pSpr->uv[1].us16[1];
        pSpr->uv[1].us16[1] = pSpr->uv[3].us16[1];
        pSpr->uv[3].us16[1] = val;
    } else {
        val = pSpr->uv[0].us16[0];
        pSpr->uv[0].us16[0] = pSpr->uv[1].us16[0];
        pSpr->uv[1].us16[0] = val;

        val = pSpr->uv[2].us16[0];
        pSpr->uv[2].us16[0] = pSpr->uv[3].us16[0];
        pSpr->uv[3].us16[0] = val;
    }
}

/*
================
Sprite_init

Sets up a sprite at (xx, yy) that shows the whole image tex of the group grp in its size and its own colours.
A negative tex means no texture; size, colour and depth are left to the caller then.
================
*/
void Sprite_init(StSprite *pSpr, int grp, int tex, int xx, int yy, int flag)
{
    StImage *ptImage;
    u_short ww;    // our name
    u_short hh;    // our name

    pSpr->flag = flag;
    pSpr->grp_tex = (grp << 16) | tex;
    pSpr->tex = tex;
    if (pSpr->tex >= 0) {
        ptImage = Image_getImage(grp, tex);
        ww = Image_getW(ptImage);
        hh = Image_getH(ptImage);
        pSpr->flag |= 0x1;
        pSpr->zz = 0xFFFF94;
        Sprite_setUV_Ez(pSpr);
        Sprite_setRGBA(pSpr, 128, 128, 128, 128);
        Sprite_setRect(pSpr, xx, yy, ww, hh);
    }
    pSpr->next = NULL;
}

/*
================
Sprite_setRect_Ez

Puts a sprite at (xx, yy), as large as its texture, or 32 by 16 pixels without one
================
*/
void Sprite_setRect_Ez(StSprite *pSpr, int xx, int yy)
{
    u_short ww;
    u_short hh;
    StImage *ptImage;

    if (pSpr->tex >= 0) {
        ptImage = Image_getImage(pSpr->grp_tex >> 16, pSpr->tex & 0xFFFF);
        ww = Image_getW(ptImage);
        hh = Image_getH(ptImage);
    } else {
        ww = 32;
        hh = 16;
    }

    Sprite_setRect(pSpr, xx, yy, ww, hh);
}

/*
================
Sprite_initEz

Sets up a sprite like Sprite_init(), but leaves its place on the screen to the caller
================
*/
void Sprite_initEz(StSprite *pSpr, int grp, int tex, int flag)
{
    pSpr->grp_tex = (grp << 16) | tex;
    pSpr->tex = tex;
    pSpr->flag = flag;
    if (pSpr->tex >= 0) {
        pSpr->flag |= 0x1;
        pSpr->zz = 0xFFFF94;
        Sprite_setUV_Ez(pSpr);
    }
    Sprite_setRGBA(pSpr, 128, 128, 128, 128);
    pSpr->next = NULL;
}

/*
================
Sprt3D_init

Sets up a sprite at the place vec3 of the scene that faces the viewer and shows the image tex of the group grp. rate is its size, times that of the
image.
================
*/
void Sprt3D_init(StSprt3D *spr3D, int grp, int tex, StVector3 *vec3, float rate, int flag)
{
    StImage *ptImage;
    u_short ww;    // our name
    u_short hh;    // our name

    Sprite_initEz(&spr3D->sprite, grp, tex, 0);
    spr3D->sprite.grp_tex = (grp << 16) | tex;
    spr3D->sprite.flag = flag;
    spr3D->pos.x = vec3->x;
    spr3D->pos.y = vec3->y;
    spr3D->pos.z = vec3->z;
    spr3D->pos.w = 1.0f;

    if (tex >= 0) {
        ptImage = Image_getImage(grp, tex);
        ww = Image_getW(ptImage);
        hh = Image_getH(ptImage);
        spr3D->sprite.flag |= 0x1;
        Sprite_setUV_Ez(&spr3D->sprite);
        Sprite_setRGBA(&spr3D->sprite, 128, 128, 128, 128);
        spr3D->rate = rate;
        spr3D->xyw.x = ww * 0.5f;
        spr3D->xyw.y = hh * 0.5f;
    }

    spr3D->xyw.z = spr3D->xyw.w = 0.0f;
    spr3D->next = NULL;
    spr3D->qrot = qtBase;
}

/*
================
Sprt3D_entry

Enters a sprite in the scene for this frame
================
*/
void Sprt3D_entry(StSprt3D *spr3D)
{
    if (!spr3D_Root) {
        spr3D_Root = spr3D;
        spr3D->next = NULL;
    } else {
        spr3D->next = spr3D_Root;
        spr3D_Root = spr3D;
    }
}

/*
================
sprTrans

Works out where the four corners of a sprite in the scene lie on the screen, and writes them into it. Returns its distance, or 0 when a corner lies
outside the screen or the distance isn't between nearclip and farclip.
================
*/
int sprTrans(StSprt3D *spr, StMatrix *screenCamera, float nearclip, float farclip)
{
    StVector4 xyw;
    StVector4 r1;
    StVector4 r2;
    StVector4 upleft;
    StVector4 upright;
    StVector4 downright;
    StVector4 downleft;
    int clipflag;
    GsRegster reg_ret[2];
    StMatrix rotmat;

    sceVu0ApplyMatrix(&r1.x, (sceVu0FVECTOR *) screenCamera, &spr->pos.x);
    sceVu0DivVector(&r2.x, &r1.x, r1.w);

    xyw.x = spr->xyw.x * spr->rate / pDefaultGC->camera.viewangle;
    xyw.y = spr->xyw.y * spr->rate / pDefaultGC->camera.viewangle;
    sceVu0DivVector(&xyw.x, &xyw.x, r1.w);

    rotmat = qtToMatrix(spr->qrot);
    upleft = (StVector4) { -xyw.x, -xyw.y, 0.0f, 1.0f };
    upright = (StVector4) { xyw.x, -xyw.y, 0.0f, 1.0f };
    downleft = (StVector4) { -xyw.x, xyw.y, 0.0f, 1.0f };
    downright = (StVector4) { xyw.x, xyw.y, 0.0f, 1.0f };

    sceVu0ApplyMatrix(&upleft.x, (sceVu0FVECTOR *) &rotmat, &upleft.x);
    sceVu0ApplyMatrix(&upright.x, (sceVu0FVECTOR *) &rotmat, &upright.x);
    sceVu0ApplyMatrix(&downleft.x, (sceVu0FVECTOR *) &rotmat, &downleft.x);
    sceVu0ApplyMatrix(&downright.x, (sceVu0FVECTOR *) &rotmat, &downright.x);
    upleft.z = upleft.w = upright.z = upright.w = downleft.z = downleft.w = downright.z = downright.w = 0.0f;

    upleft.y *= pDefaultGC->screen.aspect_y;
    upright.y *= pDefaultGC->screen.aspect_y;
    downleft.y *= pDefaultGC->screen.aspect_y;
    downright.y *= pDefaultGC->screen.aspect_y;

    sceVu0AddVector(&upleft.x, &upleft.x, &r2.x);
    sceVu0AddVector(&upright.x, &upright.x, &r2.x);
    sceVu0AddVector(&downleft.x, &downleft.x, &r2.x);
    sceVu0AddVector(&downright.x, &downright.x, &r2.x);

    clipflag = (r1.w < nearclip) | (r1.w > farclip) | sceVu0ClipScreen(&upleft.x) | sceVu0ClipScreen(&upright.x)
            | sceVu0ClipScreen(&downleft.x) | sceVu0ClipScreen(&downright.x);
    if (clipflag) {
        return 0;
    }

    sceVu0FTOI4Vector((int *) reg_ret, &upleft.x);
    spr->sprite.xy[0].us16[0] = reg_ret[0].us16[0];
    spr->sprite.xy[0].us16[1] = reg_ret[0].us16[2];
    spr->sprite.xy[3].ui32[1] = spr->sprite.xy[2].ui32[1] = spr->sprite.xy[1].ui32[1] = spr->sprite.xy[0].ui32[1] = reg_ret[1].ui32[0] >> 4;

    sceVu0FTOI4Vector((int *) reg_ret, &upright.x);
    spr->sprite.xy[1].us16[0] = reg_ret[0].us16[0];
    spr->sprite.xy[1].us16[1] = reg_ret[0].us16[2];

    sceVu0FTOI4Vector((int *) reg_ret, &downleft.x);
    spr->sprite.xy[2].us16[0] = reg_ret[0].us16[0];
    spr->sprite.xy[2].us16[1] = reg_ret[0].us16[2];

    sceVu0FTOI4Vector((int *) reg_ret, &downright.x);
    spr->sprite.xy[3].us16[0] = reg_ret[0].us16[0];
    spr->sprite.xy[3].us16[1] = reg_ret[0].us16[2];

    return r1.w;
}

/*
================
Sprt3D_draw

Enters the sprites in the scene into the lists of those on the screen, unless they lie outside, and empties their own list
================
*/
static void Sprt3D_draw(void)
{
    StSprt3D *draw3D = spr3D_Root;
    int zz;

    while (draw3D) {
        zz = sprTrans(draw3D, (StMatrix *) pDefaultGC->screen.fm_cameraview, 90.0f, 900000.0f);
        if (zz != 0) {
            if (draw3D->sprite.flag & 0xE) {
                draw3D->sprite.zz = -zz;
                Sprite_entryZSort(&draw3D->sprite);
            } else {
                Sprite_entry(&draw3D->sprite);
            }
        }
        draw3D = draw3D->next;
    }

    spr3D_Root = NULL;
}
