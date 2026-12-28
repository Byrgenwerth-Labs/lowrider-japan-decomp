// alphaobj.c -- sorting and drawing transparent 3D objects by distance from the camera

// The original's file had no prototype for Vif1_entryObj3D()
#define Vif1_entryObj3D SharedVif1_entryObj3D
#include "common.h"
#undef Vif1_entryObj3D

static int AlphaObj_compare(void *first, void *second);
static int AlphaObj_compareRev(void *first, void *second);

/*
================
AlphaObj_init

Clears the transparent-object sorter with no array allocated
================
*/
void AlphaObj_init(StAlphaSort *as)
{
    as->alphaobj_max = 0;
    as->alphaobj_num = 0;
    as->alphaobj_sortarray = NULL;
}

/*
================
AlphaObj_create

Allocates the sort array for up to max objects and builds the two GS depth-mask packets. Returns 1 on success, or 0 if allocation fails.
================
*/
int AlphaObj_create(StAlphaSort *as, int max)
{
    if (as->alphaobj_sortarray) {
        Qfree(as->alphaobj_sortarray);
    }

    as->alphaobj_sortarray = Qalloc(max * sizeof(StAlphaObjTag));
    as->alphaobj_max = max;
    as->alphaobj_num = 0;
    if (!as->alphaobj_sortarray) {
        return 0;
    }

    // the alpha test never passes, so that only the depth is written
    {
        StDmaEnv *dmap = ptrSprRam;    // our name

        DmaEnv_open(dmap, as->alphaobj_dmatag_start);
        DmaEnv_entry(dmap, &as->objmask, 2, DMAENV_DIRECT | DMAENV_REF);
        DmaEnv_close(dmap);
        as->objmask.test = SCE_GS_SET_TEST(1, 0, 0, 2, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
        as->objmask.test_reg = SCE_GS_TEST_1;
        as->objmask.giftag.NLOOP = 1;
        as->objmask.giftag.EOP = 1;
        as->objmask.giftag.PRE = 0;
        as->objmask.giftag.FLG = SCE_GIF_PACKED;
        as->objmask.giftag.NREG = 1;
        as->objmask.giftag.REGS0 = SCE_GIF_PACKED_AD;
    }
    // back to drawing with a test of the depth alone
    {
        StDmaEnv *dmap = ptrSprRam;    // our name

        DmaEnv_open(dmap, as->alphaobj_dmatag_end);
        DmaEnv_entry(dmap, &as->objdraw, 2, DMAENV_DIRECT | DMAENV_REF);
        DmaEnv_close(dmap);
        as->objdraw.test = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
        as->objdraw.test_reg = SCE_GS_TEST_1;
        as->objdraw.giftag.NLOOP = 1;
        as->objdraw.giftag.EOP = 1;
        as->objdraw.giftag.PRE = 0;
        as->objdraw.giftag.FLG = SCE_GIF_PACKED;
        as->objdraw.giftag.NREG = 1;
        as->objdraw.giftag.REGS0 = SCE_GIF_PACKED_AD;
    }

    return 1;
}

/*
================
AlphaObj_destroy

Frees the sort array allocated by AlphaObj_create()
================
*/
void AlphaObj_destroy(StAlphaSort *as)
{
    if (as->alphaobj_sortarray) {
        Qfree(as->alphaobj_sortarray);
        as->alphaobj_sortarray = NULL;
    }
}

/*
================
AlphaObj_loopinit

Resets the queued object count at the start of a frame
================
*/
void AlphaObj_loopinit(StAlphaSort *as)
{
    as->alphaobj_num = 0;
}

/*
================
AlphaObj_entry

Queues a transparent object for sorting and drawing if the array still has room. mode 1 draws a depth-only mask pass before the colour pass.
================
*/
void AlphaObj_entry(StAlphaSort *as, StObj3D *obj, int mode)
{
    if (as->alphaobj_num < as->alphaobj_max) {
        as->alphaobj_sortarray[as->alphaobj_num].obj = obj;
        as->alphaobj_sortarray[as->alphaobj_num].mode = mode;
        as->alphaobj_num++;
    }
}

/*
================
AlphaObj_compare

qsort comparator that orders entries by ascending camera distance. Returns -1, 1 or 0.
================
*/
static int AlphaObj_compare(void *first, void *second)
{
    float a;
    float b;

    a = ((StAlphaObjTag *) first)->dist;
    b = ((StAlphaObjTag *) second)->dist;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

/*
================
AlphaObj_compareRev

qsort comparator that orders entries by descending camera distance so farther objects draw first. Returns 1, -1 or 0.
================
*/
static int AlphaObj_compareRev(void *first, void *second)
{
    float a;
    float b;

    a = ((StAlphaObjTag *) first)->dist;
    b = ((StAlphaObjTag *) second)->dist;
    if (a < b) {
        return 1;
    }
    if (a > b) {
        return -1;
    }
    return 0;
}

/*
================
AlphaObj_sortdisplay

Sorts queued transparent objects back-to-front from cam, breaks distance ties by object id, and submits their textures and draw packets to VIF1
================
*/
void AlphaObj_sortdisplay(StAlphaSort *as, StCamera *cam)
{
    StMatrix cammat;
    int ii;
    int cur_grp_id;
    int cur_tex_id;
    StAlphaObjTag *array;
    int same_cnt;
    int kk;
    int ll;
    int idx;
    StObj3D *tmp;    // our name
    StImage *ptImage;    // our name

    if (as->alphaobj_num <= 0) {
        return;
    }

    Vif1_entryDmaRef(Vif1_getDefNLight(), 13);

    array = as->alphaobj_sortarray;
    cameraMakeMatrixCameraOnly(cam, &cammat);
    for (ii = 0; ii < as->alphaobj_num; ii++) {
        StVector4 pos;    // our name

        sceVu0ApplyMatrix(&pos.x, (sceVu0FVECTOR *) &cammat, array[ii].obj->pEntryWork[Vif1_order_id]->local_world[3]);
        array[ii].dist = pos.z;
    }

    qsort(array, as->alphaobj_num, sizeof(StAlphaObjTag), (int (*)(const void *, const void *)) AlphaObj_compareRev);

    // objects at the same distance are put in the order of their numbers; the modes stay where they were
    for (ii = same_cnt = 0; ii < as->alphaobj_num - 1; ii++) {
        if (array[ii].dist == array[ii + 1].dist) {
            if (array[ii].obj->my_id > array[ii + 1].obj->my_id) {
                tmp = array[ii].obj;
                array[ii].obj = array[ii + 1].obj;
                array[ii + 1].obj = tmp;
            }
            same_cnt++;
        } else {
            if (same_cnt >= 2) {
                idx = ii - same_cnt;
                for (ll = 0; ll < same_cnt; ll++) {
                    for (kk = 0; kk < same_cnt; kk++) {
                        if (array[idx + kk].obj->my_id > array[idx + kk + 1].obj->my_id) {
                            tmp = array[idx + kk].obj;
                            array[idx + kk].obj = array[idx + kk + 1].obj;
                            array[idx + kk + 1].obj = tmp;
                        }
                    }
                }
            }
            same_cnt = 0;
        }
    }
    if (same_cnt >= 2) {
        idx = ii - same_cnt;
        for (ll = 0; ll < same_cnt; ll++) {
            for (kk = 0; kk < same_cnt; kk++) {
                if (array[idx + kk].obj->my_id > array[idx + kk + 1].obj->my_id) {
                    tmp = array[idx + kk].obj;
                    array[idx + kk].obj = array[idx + kk + 1].obj;
                    array[idx + kk + 1].obj = tmp;
                }
            }
        }
    }

    cur_grp_id = -999;
    cur_tex_id = -999;
    for (ii = 0; ii < as->alphaobj_num; ii++) {
        if (array[ii].obj->tex1_id >= 0) {
            if (array[ii].obj->tex1_id != cur_tex_id || array[ii].obj->tex1_grp != cur_grp_id) {
                ptImage = Image_getImage(array[ii].obj->tex1_grp, array[ii].obj->tex1_id);
                Image_vif1entry(ptImage);
                cur_tex_id = array[ii].obj->tex1_id;
                cur_grp_id = array[ii].obj->tex1_grp;
            }
        }
        if (array[ii].mode == 1) {
            Vif1_entryDmaCall(as->alphaobj_dmatag_start);
            Vif1_entryObj3D(array[ii].obj);
            Vif1_entryDmaCall(as->alphaobj_dmatag_end);
        }
        Vif1_entryObj3D(array[ii].obj);
    }
}
