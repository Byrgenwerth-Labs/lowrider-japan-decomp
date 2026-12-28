// sg.c -- scene graphs: scenes of 3D objects, their transforms, drawing, shadows and events

#include "common.h"
#include "baselib/util/mathu.h"
#include "baselib/util/quaternion.h"
#include "baselib/sysv/sg.h"

static void SG_creteObj3D(StSG *ptSG, int obj_id, void *model);
static void SG_resetObj3D(StSG *ptSG, int obj_id);

/*
================
SG_creteObj3D

Sets up one 3D object of the scene from its scene entry and model data, applying its textures, drawing flags and shadow object
================
*/
static void SG_creteObj3D(StSG *ptSG, int obj_id, void *model)
{
    StVu1Obj *vu1;
    StObj3D *obj;
    StScn *scn;
    int scn_flag;

    vu1 = model;
    obj = &ptSG->obj[obj_id];
    scn = &ptSG->tScnf.data[obj_id];
    scn_flag = scn->flag;

    Obj3D_init(obj);
    obj->my_id = obj_id;
    obj->pos = scn->pos;
    obj->scale = scn->scale;
    obj->qrot = qtNormalize(scn->qrot);
    obj->clip_max_r = scn->max_r;

    if (scn->tex_id0 >= 0) {
        Obj3D_setTex1(obj, ptSG->pic_group, scn->tex_id0);
    }
    if (scn->tex_id1 >= 0) {
        Obj3D_setTex2(obj, ptSG->pic_group, scn->tex_id1);
    }

    obj->pVu1Obj = (int *) &vu1->data;
    obj->size = vu1->size >> 4;

    if (scn_flag & 0x2) {
        scn_flag |= 0x20;
    }
    if (scn_flag & 0x10) {
        obj->flag |= 0x40;
    } else if (scn_flag & 0x8) {
        obj->flag |= 0x20;
    }
    if (scn_flag & 0x4) {
        obj->flag |= 0x2000;
        scn_flag |= 0x20;
    }
    if (scn_flag & 0x1) {
        obj->flag |= 0x10;
    }
    if (scn_flag & 0x200) {
        obj->flag |= 0x8;
    }
    if (scn_flag & 0x3301E0) {
        obj->forth_prim_mask = 0x7F8;
        obj->flag |= 0x4000;
    }

    if (scn_flag & 0x100) {
        if (scn_flag & 0x20) {
            obj->forth_func = 10;
        } else {
            obj->forth_func = 4;
        }
    } else if (scn_flag & 0x80) {
        obj->forth_func = 2;
    } else if (scn_flag & 0x40) {
        if (scn_flag & 0x20) {
            obj->forth_func = 9;
        } else {
            obj->forth_func = 3;
        }
    } else if (scn_flag & 0x20) {
        obj->forth_func = 7;
    }

    if (scn_flag & 0x40000) {
        obj->flag |= 0x10000;
    } else if (scn_flag & 0x80000) {
        obj->flag |= 0x40000;
    }
    if (scn_flag & 0x10000) {
        obj->forth_prim_set = 0x40;
        obj->flag |= 0x80;
        obj->alpha1 = scn->fixed_alpha_val;
    } else if (scn_flag & 0x20000) {
        obj->forth_prim_set = 0x40;
        obj->flag |= 0x200;
    }
    if (scn_flag & 0x1000000) {
        obj->flag |= 0x20000000;
    }

    Obj3D_create(obj);
    if (scn_flag & 0x400) {
        Obj3D_createShadowObj(obj);
    }
}

/*
================
SG_init

Builds a scene graph from packed scene data that is already in memory
================
*/
void SG_init(StSG *ptSG, void *packed_bg_data, int pic_group)
{
    SG_create(ptSG, packed_bg_data, pic_group);
}

/*
================
SG_create

Unpacks a scene from memory and builds its 3D objects, parent links and event table. Prepares the texture sort order and animation flags for drawing.
================
*/
void SG_create(StSG *ptSG, void *packed_bg_data, int pic_group)
{
    StScn *scn;
    int ii;
    StPackFile tPackSG;
    StObj3D *oya;
    StObj3D *lnk;

    memset(ptSG, 0, sizeof(StSG));
    ptSG->flag |= 0x2;
    ptSG->bg_file = packed_bg_data;
    ptSG->pic_group = pic_group;
    ptSG->force_draw_stop = 0;

    Pack_set(&tPackSG, packed_bg_data);
    Pack_set(&ptSG->tPack3D, Pack_getAt(&tPackSG, 0));
    Scn_set(&ptSG->tScnf, Pack_getAt(&tPackSG, 1));
    Pack_set(&ptSG->tPackPath, Pack_getAt(&tPackSG, 2));
    Pack_set(&ptSG->tPackKF, Pack_getAt(&tPackSG, 3));
    Pack_set(&ptSG->tPackColi, Pack_getAt(&tPackSG, 4));

    ptSG->obj = Qalloc(sizeof(StObj3D) * ptSG->tScnf.hd.num);
    ptSG->num_obj = ptSG->tScnf.hd.num;
    for (ii = 0; ii < ptSG->num_obj; ii++) {
        scn = &ptSG->tScnf.data[ii];
        if (scn->game_flag & 0x8) {
            ptSG->num_event++;
        }
        if (scn->flag & 0x40) {
            if (fabsf(scn->pos.x) < 0.1f) {
                scn->pos.x = 0.0f;
            }
            if (fabsf(scn->pos.y) < 0.1f) {
                scn->pos.y = 0.0f;
            }
            if (fabsf(scn->pos.z) < 0.1f) {
                scn->pos.z = 0.0f;
            }
        }
        SG_creteObj3D(ptSG, ii, Pack_getAt(&ptSG->tPack3D, scn->my_id));
        if (scn->oya_id >= 0) {
            ptSG->obj[ii].oya_obj = &ptSG->obj[scn->oya_id];
        }
    }

    if (ptSG->num_event > 0) {
        ptSG->ev_scn_idx = Qalloc(sizeof(int) * ptSG->num_event);
    }
    ptSG->isDummyKF = 0;
    ptSG->num_event = 0;
    for (ii = 0; ii < ptSG->num_obj; ii++) {
        if (ptSG->tScnf.data[ii].game_flag & 0x8) {
            ptSG->ev_scn_idx[ptSG->num_event] = ii;
            ptSG->num_event++;
        }
        oya = ptSG->obj[ii].oya_obj;
        if (oya) {
            lnk = oya;
            while (lnk->next) {
                lnk = lnk->next;
            }
            lnk->next = &ptSG->obj[ii];
        }
    }

    ptSG->texsort_idx = Qalloc(sizeof(short) * ptSG->tScnf.hd.num);
    SG_makeTexSortIdx(ptSG);
    SG_setAnimFlag(ptSG);
}

/*
================
SG_fakeNormal

Recomputes reflective vertex normals for flagged objects in the scene with the root object held at the origin. Restores the root transform afterwards.
================
*/
void SG_fakeNormal(StSG *ptSG, float brend)
{
    StScn *scn;
    int ii;
    StQuat qt;
    StVector3 pos;

    pos = ptSG->obj->pos;
    qt = ptSG->obj->qrot;
    ptSG->obj->qrot = qtBase;
    ptSG->obj->pos.x = 0.0f;
    ptSG->obj->pos.y = 0.0f;
    ptSG->obj->pos.z = 0.0f;
    SG_calc_clear(ptSG);

    for (ii = 0; ii < ptSG->num_obj; ii++) {
        scn = &ptSG->tScnf.data[ii];
        if (scn->flag & 0x40) {
            SG_calc_obj(ptSG, ii);
            Vu1obj_reflectNormal(Pack_getAt(&ptSG->tPack3D, scn->my_id), (StMatrix *) Obj3D_getLocalWorldMatrix(&ptSG->obj[ii]), brend);
        }
    }

    ptSG->obj->pos = pos;
    ptSG->obj->qrot = qt;
    SG_calc_clear(ptSG);

    return;
}

/*
================
SG_makeTexSortIdx

Fills the scene's texture sort table by grouping object indices in order of their primary texture
================
*/
void SG_makeTexSortIdx(StSG *ptSG)
{
    int ii;
    int kk;
    int num_set;
    int image_max;
    StScn *scn;

    scn = ptSG->tScnf.data;
    if (!ptSG->texsort_idx) {
        return;
    }

    image_max = Image_getImages(ptSG->pic_group);
    num_set = 0;
    for (kk = -1; kk < image_max; kk++) {
        for (ii = 0; ii < ptSG->num_obj; ii++) {
            if (scn[ii].tex_id0 == kk) {
                ptSG->texsort_idx[num_set] = ii;
                num_set++;
            }
        }
    }
}

/*
================
SG_read_init

Loads a scene's texture pack and scene file from disc and builds the scene if its texture group is empty.
Marks the scene as owning the loaded data so SG_destroy() frees it.
================
*/
void SG_read_init(StSG *ptSG, int picf, int pic_group, int pack_bg)
{
    StFileInfo *fip;

    if (Image_numImage(pic_group) != 0) {
        return;
    }

    Image_addPackedMPic(picf, pic_group, 0, 0);
    sceGsSyncV(0);
    fip = FS_fileLoad(pack_bg, NULL, 0, 0, gFsDefaultMedia);
    ptSG->bg_file = fip->address;
    SG_create(ptSG, fip->address, pic_group);
    ptSG->flag |= 0x1;
}

/*
================
SG_setDefaultArragne

Resets every object in the scene to its initial position, scale, rotation and clipping radius from the scene data
================
*/
void SG_setDefaultArragne(StSG *ptSG)
{
    int ii;
    StObj3D *obj;
    StScn *scn;

    for (ii = 0; ii < ptSG->num_obj; ii++) {
        scn = &ptSG->tScnf.data[ii];
        obj = &ptSG->obj[ii];
        obj->pos = scn->pos;
        obj->scale = scn->scale;
        obj->qrot = qtNormalize(scn->qrot);
        obj->clip_max_r = scn->max_r;
    }
}

/*
================
SG_calcAll

Recalculates the world transform matrix of every object in the scene
================
*/
void SG_calcAll(StSG *ptSG)
{
    int ii;
    StObj3D *obj;

    SG_calc_clear(ptSG);
    obj = ptSG->obj;
    for (ii = 0; ii < ptSG->num_obj; ii++, obj++) {
        Obj3D_makeLWM_F(obj);
    }
}

/*
================
SG_calcPreset

Recalculates every object's world transform matrix in the scene and copies it into the other double-buffer slot
================
*/
void SG_calcPreset(StSG *ptSG)
{
    int ii;
    StObj3D *obj;

    SG_calc_clear(ptSG);
    obj = ptSG->obj;
    for (ii = 0; ii < ptSG->num_obj; ii++, obj++) {
        Obj3D_makeLWM_F(obj);
        Obj3D_syncLocalMatrix(obj);
    }
}

/*
================
SG_calcMinimum

Recalculates world transform matrices only for objects that animate, face the camera or move with it, then clears the calculated flags
================
*/
void SG_calcMinimum(StSG *ptSG)
{
    int ii;
    StObj3D *obj;

    obj = ptSG->obj;
    for (ii = 0; ii < ptSG->num_obj; ii++, obj++) {
        if (obj->flag & 0x10002060) {
            Obj3D_makeLWM_F(obj);
        }
    }
    SG_calc_clear(ptSG);
}

/*
================
SG_draw

Updates scene transforms according to calc_mode and queues every visible object for drawing.
Transparent objects go to the alpha-sort list, opaque ones switch textures as needed, and deb_draw enables drawing of event objects.
================
*/
void SG_draw(StSG *ptSG, StViewClip *viewclip, int deb_draw, int calc_mode)
{
    int ii;
    StObj3D *obj;
    StScn *scn;
    int cur_tex_id;

    scn = ptSG->tScnf.data;
    if (ptSG->force_draw_stop) {
        return;
    }

    switch (calc_mode & 0x3) {
    case 0:
        SG_calcAll(ptSG);
        break;
    case 1:
        SG_calcMinimum(ptSG);
        break;
    case 2:
        break;
    }

    cur_tex_id = -999;
    if (calc_mode & 0x8) {
        for (ii = 0; ii < ptSG->num_obj; ii++) {
            obj = &ptSG->obj[ptSG->texsort_idx[ii]];
            if (obj->flag & 0x10) {
                continue;
            }
            if (!deb_draw && (scn[ii].game_flag & 0x8)) {    // BUG: ii counts in the order of the textures, scn in that of the scene
                continue;
            }
            if (obj->flag & 0x280) {
                AlphaObj_entry(&pDefaultGC->AlphaSort, obj, 1);
                continue;
            }
            if (obj->tex1_id >= 0 && obj->tex1_id != cur_tex_id) {
                Image_vif1entry(Image_getImage(obj->tex1_grp, obj->tex1_id));
                cur_tex_id = obj->tex1_id;
            }
            Vif1_entryObj3D(obj);
        }
    } else {
        for (ii = 0; ii < ptSG->num_obj; ii++) {
            obj = &ptSG->obj[ptSG->texsort_idx[ii]];
            if (obj->flag & 0x10) {
                continue;
            }
            if (!deb_draw && (scn[ii].game_flag & 0x8)) {    // BUG: ii counts in the order of the textures, scn in that of the scene
                continue;
            }
            if (!CameraViewClipCheck(viewclip, (StVector4 *) Obj3D_getEntriWork(obj)->local_world[3], obj->clip_max_r)) {
                continue;
            }
            if (obj->flag & 0x280) {
                AlphaObj_entry(&pDefaultGC->AlphaSort, obj, 1);
                continue;
            }
            if (obj->tex1_id >= 0 && obj->tex1_id != cur_tex_id) {
                Image_vif1entry(Image_getImage(obj->tex1_grp, obj->tex1_id));
                cur_tex_id = obj->tex1_id;
            }
            Vif1_entryObj3D(obj);
        }
    }
}

/*
================
SG_draw_sel

Updates scene transforms according to calc_mode and draws only the single opaque object matching obj_id if it passes visibility and view-clip checks
================
*/
void SG_draw_sel(StSG *ptSG, StViewClip *viewclip, int deb_draw, int calc_mode, int obj_id)
{
    int ii;
    StObj3D *obj;
    StScn *scn;
    int cur_tex_id;

    scn = ptSG->tScnf.data;
    if (ptSG->force_draw_stop) {
        return;
    }

    switch (calc_mode & 0x3) {
    case 0:
        SG_calcAll(ptSG);
        break;
    case 1:
        SG_calcMinimum(ptSG);
        break;
    case 2:
        break;
    }

    cur_tex_id = -999;
    for (ii = 0; ii < ptSG->num_obj; ii++) {
        if (ptSG->texsort_idx[ii] != obj_id) {
            continue;
        }
        obj = &ptSG->obj[ptSG->texsort_idx[ii]];
        if (obj->flag & 0x10) {
            continue;
        }
        if (!deb_draw && (scn[ii].game_flag & 0x8)) {    // BUG: as in SG_draw()
            continue;
        }
        if (!CameraViewClipCheck(viewclip, (StVector4 *) Obj3D_getEntriWork(obj)->local_world[3], obj->clip_max_r)) {
            continue;
        }
        if (obj->flag & 0x280) {
            continue;
        }
        if (obj->tex1_id >= 0 && obj->tex1_id != cur_tex_id) {
            Image_vif1entry(Image_getImage(obj->tex1_grp, obj->tex1_id));
            cur_tex_id = obj->tex1_id;
        }
        Vif1_entryObj3D(obj);
    }
}

/*
================
SG_calc_clear

Clears the calculated-matrix flag on every object in the scene so their transforms will be recomputed next time
================
*/
void SG_calc_clear(StSG *ptSG)
{
    int ii;
    StObj3D *obj;

    obj = ptSG->obj;
    for (ii = 0; ii < ptSG->num_obj; ii++, obj++) {
        obj->flag &= ~0x80000000;
    }
}

/*
================
SG_obj_calc_clear

Clears the calculated-matrix flag on one object in the scene so its transform will be recomputed next time
================
*/
void SG_obj_calc_clear(StSG *ptSG, int obj)
{
    ptSG->obj[obj].flag &= ~0x80000000;
}

/*
================
SG_calc_obj

Recalculates the world transform matrix of one object in the scene
================
*/
void SG_calc_obj(StSG *ptSG, int obj_id)
{
    Obj3D_makeLWM_F(&ptSG->obj[obj_id]);
}

/*
================
SG_draw_shadowmap_obj

Queues a root object and its linked children for shadow-map rendering if they cast shadows and lie inside both the camera and shadow-map view frustums
================
*/
void SG_draw_shadowmap_obj(StSG *ptSG, int obj_id, StShadowMapObj *shadowmap, StViewClip *viewclip)
{
    StObj3D *obj;
    StScn *scn;

    scn = ptSG->tScnf.data;
    if (ptSG->obj[obj_id].oya_obj) {
        return;
    }

    obj = &ptSG->obj[obj_id];
    while (obj) {
        int id = obj - ptSG->obj;    // our name

        if (obj->flag & 0x1) {
            obj = obj->next;    // nothing reads it
            break;
        }
        if ((scn[id].flag & 0x402) == 0) {
            obj = obj->next;    // nothing reads it
            break;
        }
        if (CameraViewClipCheck(viewclip, (StVector4 *) Obj3D_getEntriWork(obj)->local_world[3], obj->clip_max_r)
                && CameraViewClipCheck(&shadowmap->viewclip, (StVector4 *) Obj3D_getEntriWork(obj)->local_world[3], obj->clip_max_r)) {
            Vif1_entryObj3Dshadowmap(obj);
        }
        obj = obj->next;
    }
}

/*
================
SG_draw_shadowmap

Queues every shadow-casting root object and its linked children in the scene for shadow-map rendering
when they lie inside both the camera and shadow-map view frustums.
Returns the number of objects queued.
================
*/
int SG_draw_shadowmap(StSG *ptSG, StShadowMapObj *shadowmap, StViewClip *viewclip)
{
    int ii;
    StObj3D *obj;
    StScn *scn;
    int shadowdisp;

    scn = ptSG->tScnf.data;
    shadowdisp = 0;

    for (ii = 0; ii < ptSG->num_obj; ii++) {
        if (ptSG->obj[ii].oya_obj) {
            continue;
        }

        obj = &ptSG->obj[ii];
        while (obj) {
            int obj_id = obj - ptSG->obj;    // our name

            if (obj->flag & 0x1) {
                obj = obj->next;
                continue;
            }
            if ((scn[obj_id].flag & 0x402) == 0) {
                obj = obj->next;
                continue;
            }
            if (CameraViewClipCheck(viewclip, (StVector4 *) Obj3D_getEntriWork(obj)->local_world[3], obj->clip_max_r)
                    && CameraViewClipCheck(&shadowmap->viewclip, (StVector4 *) Obj3D_getEntriWork(obj)->local_world[3], obj->clip_max_r)) {
                Vif1_entryObj3Dshadowmap(obj);
                shadowdisp++;
            }
            obj = obj->next;
        }
    }

    return shadowdisp;
}

/*
================
SG_draw_shadow

Projects and queues flat ground shadows for every shadow-casting object in the scene that falls inside the camera view frustum.
Returns the number of shadows queued, or 0 if drawing is stopped.
================
*/
int SG_draw_shadow(StSG *ptSG, StViewClip *viewclip)
{
    int ii;
    StObj3D *obj;
    StScn *scn;
    int shadowdisp;
    sceVu0FMATRIX mat;

    scn = ptSG->tScnf.data;
    shadowdisp = 0;
    if (ptSG->force_draw_stop) {
        return 0;
    }

    Vif1_entryTest6dest();
    Vif1_entryDmaRef(&tVifLtShadow, 13);
    sceVu0DropShadowMatrix(mat, pDefaultGC->light.fvNLight[0], 0.0f, -1.0f, 0.0f, 0);

    for (ii = 0; ii < ptSG->num_obj; ii++) {
        if ((scn[ii].flag & 0x400) == 0) {
            continue;
        }
        obj = &ptSG->obj[ii];
        sceVu0MulMatrix(Obj3D_getShadowLocalWorldMatrix(obj), mat, Obj3D_getLocalWorldMatrix(obj));
        if (!CameraViewClipCheck(viewclip, (StVector4 *) Obj3D_getShadowEntriWork(obj)->local_world[3], obj->clip_max_r)) {
            continue;
        }
        Vif1_entryObj3Dshadow(obj);
        shadowdisp++;
    }

    Vif1_entryDmaRef(Vif1_getDefNLight(), 13);
    Vif1_entryTest6();

    return shadowdisp;
}

/*
================
SG_destroy

Frees every object, buffer, light setting and shadow map owned by an initialised scene,
along with its textures and scene file if loaded from disc, then clears the scene structure
================
*/
void SG_destroy(StSG *ptSG)
{
    int ii;

    if ((ptSG->flag & 0x2) == 0) {
        return;
    }

    for (ii = 0; ii < ptSG->num_obj; ii++) {
        Obj3D_destroy(&ptSG->obj[ii]);
    }
    if (ptSG->flag & 0x1) {
        Image_deleteGroup(ptSG->pic_group);
        Qfree(ptSG->bg_file);
    }
    Qfree(ptSG->obj);
    Qfree(ptSG->texsort_idx);
    if (ptSG->ev_scn_idx) {
        Qfree(ptSG->ev_scn_idx);
    }
    if (ptSG->light_setting) {
        LightSetting_destroy(ptSG->light_setting);
        Qfree(ptSG->light_setting);
    }
    if (ptSG->shadowmap.make[0]) {
        ShadowMap_destroy(&ptSG->shadowmap);
    }
    memset(ptSG, 0, sizeof(StSG));
}

const StQuat qt_light = { 0.0f, 1.0f, 0.0f, 0.0f };

const StVector4 v4_light = { 0.0f, 1.0f, 0.0f, 0.0f };

/*
================
SG_play_kf

Applies the current frame of a keyframe animation to the scene's objects, camera and lights,
then steps the frame forward or backward according to play_mode.
Returns 1 when the animation reaches its end (resetting it first if loop is set in forward playback), or 0 while it is still running.
================
*/
int SG_play_kf(StSG *ptSG, StMKF *mkf, int loop, int play_mode)
{
    StQuat qt;
    int ii;
    StKfa *pKfa;
    StVector4 v4;

    if (!mkf->pKfa) {
        return 0;
    }

    for (ii = 0; ii < mkf->pHd->block; ii++) {
        pKfa = &mkf->pKfa[ii];
        switch (pKfa->ptHd->obj_type) {
        case 0:
            Kfa_play(pKfa, mkf->frame, &ptSG->obj[pKfa->ptHd->kf_obj_id]);
            break;
        case 1:
            Kfa_play(pKfa, mkf->frame, &ptSG->obj[pKfa->ptHd->kf_obj_id]);
            break;
        case 2:
            gCameraMode = CAMERATYPE_NONE;
            Kfa_play_pos(pKfa, mkf->frame, (StVector3 *) &pDefaultGC->camera.pos);
            Kfa_play_qrot(pKfa, mkf->frame, &pDefaultGC->camera.rot);
            Kfa_play_lens(pKfa, mkf->frame, &pDefaultGC->camera.viewangle);
            break;
        case 3:
            if (pKfa->ptHd->rot_keys > 0) {
                if (Kfa_play_qrot(pKfa, mkf->frame, &qt)) {
                    v4 = qtRotateVector(qt, v4_light);
                    if (pKfa->ptHd->kf_obj_id < 3) {
                        SetNLight(&pDefaultGC->light, pKfa->ptHd->kf_obj_id, v4.x, v4.y, v4.z);
                    }
                }
            }
            Kfa_play_color(pKfa, mkf->frame, pDefaultGC->light.fvNLightCol[pKfa->ptHd->kf_obj_id]);
            break;
        case 4:
            pKfa->ptHd->kf_obj_id = 0;
            Kfa_play_pos(pKfa, mkf->frame, (StVector3 *) pDefaultGC->light.ptPoint_light->fvPosition);
            Kfa_play_color(pKfa, mkf->frame, pDefaultGC->light.ptPoint_light->fvCol);
            break;
        }
    }

    if (play_mode == 0) {
        if (mkf->frame < mkf->end_frame) {
            mkf->frame++;
            return 0;
        }
        if (loop) {
            MKF_resetAnim(mkf);
        }
        return 1;
    } else {
        if (mkf->frame >= 0) {
            mkf->frame--;
            return 0;
        }
    }

    return 1;
}

/*
================
SG_get_KfaPos

Finds the position keyframe at the current frame plus ofs for the track matching obj_id in a keyframe animation, ignoring directional lights.
Returns the matching keyframe, or NULL if none is found.
================
*/
StKfPos *SG_get_KfaPos(StSG *ptSG, StMKF *mkf, int obj_id, int ofs)
{
    int ii;
    StKfa *pKfa;    // our name

    if (!mkf->pKfa) {
        return NULL;
    }

    for (ii = 0; ii < mkf->pHd->block; ii++) {
        pKfa = &mkf->pKfa[ii];
        if (pKfa->ptHd->kf_obj_id == obj_id) {
            switch (pKfa->ptHd->obj_type) {
            case 0:
            case 1:
            case 2:
            case 4:
                return Kfa_getPos(pKfa, mkf->frame, ofs);
            case 3:
                break;
            }
        }
    }

    return NULL;
}

/*
================
EvKfPlayEnd

Ends a keyframe playback event and clears the scene's dummy-keyframe flag
================
*/
void EvKfPlayEnd(StEvKFPlay *eve)
{
    eve->ptSG->isDummyKF = 0;
    eve->eve.flag = 0;
}

/*
================
EvKfPlay

No-op update handler for a keyframe playback event
================
*/
void EvKfPlay(StEvKFPlay *eve)
{
}

/*
================
SG_openKfaEvent

Starts a keyframe playback event for the scene's event entry ev_id if it has an animation, marking its trigger active and loading its keyframe pack.
Returns the new event, or NULL if there is no animation or no memory for the event.
================
*/
StEvKFPlay *SG_openKfaEvent(StSG *ptSG, int ev_id)
{
    StEvKFPlay *eve;
    int kfa;
    StMEvent *pEvent;

    eve = NULL;
    pEvent = &ptSG->tMet.pEvent[ev_id];
    kfa = pEvent->kf_id;
    if (kfa >= 0) {
        eve = (StEvKFPlay *) Event_request(sizeof(StEvKFPlay), EvKfPlay, 0x8000);
        if (eve) {
            pEvent->triger_type |= 0x200;
            MKF_init(&eve->mkf, Pack_getAt(&ptSG->tPackKF, kfa));
            eve->kfa = kfa;
            eve->ev_id = ev_id;
            eve->ev_obj = pEvent->scn_id;
            eve->ptSG = ptSG;
        }
    }

    return eve;
}

int EventCameraMode[][2] = {
    { CAMERATYPE_FIX },
    { CAMERATYPE_BODY },
    { CAMERATYPE_BODY, 1 },
    { CAMERATYPE_BODY, 2 },
    { CAMERATYPE_BODY, 3 },
    { CAMERATYPE_BODY, 4 },
    { CAMERATYPE_BODY, 5 },
    { CAMERATYPE_BODY, 6 },
    { CAMERATYPE_BODY, 7 },
    { CAMERATYPE_CRANE },
    { CAMERATYPE_CRANE, 1 },
    { CAMERATYPE_CRANE, 2 },
    { CAMERATYPE_CRANE, 3 },
    { CAMERATYPE_CRANE, 4 },
    { CAMERATYPE_CRANE },
    { CAMERATYPE_CRANE },
    { CAMERATYPE_CRANE },
    { CAMERATYPE_CRANE },
    { CAMERATYPE_CRANE },
    { CAMERATYPE_CRANE },
    { CAMERATYPE_CRANE },
    { CAMERATYPE_NONE },
    { CAMERATYPE_CRANE }
};

StEvCameraCtrl *evCam = NULL;

/*
================
EvCameraCtrl

Counts down a camera event's timer while holding the camera in its event mode.
When the timer runs out, ends the event, returns the camera to fixed mode and clears the event's active camera flag.
================
*/
void EvCameraCtrl(StEvCameraCtrl *eve)
{
    eve->timer--;
    if (eve->timer <= 0) {
        eve->eve.flag = 0;
        evCam = NULL;
        gCameraMode = CAMERATYPE_FIX;
        eve->met_ev->triger_type &= ~0x400;
    } else {
        gCameraMode = EventCameraMode[eve->met_ev->camera_type][0];
    }
}

/*
================
EvCameraMotionCtrl

Steps a crane-camera motion event each frame, interpolating the camera's view angle, rotation, distance and height.
When the timer runs out, ends the event, returns the camera to fixed mode, sets the final rotation and clears the active camera flag.
================
*/
void EvCameraMotionCtrl(StEvCameraCtrl *eve)
{
    eve->timer--;
    if (eve->timer <= 0) {
        eve->eve.flag = 0;
        evCam = NULL;
        gCameraMode = CAMERATYPE_FIX;
        gCameraCraneRotate = eve->met_ev->camera_end_rad;
        eve->met_ev->triger_type &= ~0x400;
    } else {
        gCameraCraneViewAngle = eve->met_ev->camera_zoom_start
                + (eve->met_ev->camera_zoom_end - eve->met_ev->camera_zoom_start) / eve->met_ev->camera_mode_time * eve->timer;
        gCameraCraneViewAngle = gCameraCraneViewAngle / 180.0f * PI;
        gCameraCraneRotate = eve->met_ev->camera_start_rad + eve->rot_spd * (eve->met_ev->camera_mode_time - eve->timer);

        gCameraCraneDist += eve->dist_spd;
        gCameraCraneYpos += eve->height_spd;
        gCameraMode = EventCameraMode[eve->met_ev->camera_type][0];
        gCameraCraneRotate = gCameraCraneRotate * PI / 180.0f;
    }
}

/*
================
SG_openCameraEvent

Starts a camera event from pEvent, choosing motion control for crane camera types 14 and above,
and computes the per-frame rotation, distance and height steps from its duration.
Returns the new event, or NULL without memory for it.
================
*/
StEvCameraCtrl *SG_openCameraEvent(StMEvent *pEvent)
{
    StEvCameraCtrl *eve;

    if (pEvent->camera_type >= 14) {
        eve = (StEvCameraCtrl *) Event_request(sizeof(StEvCameraCtrl), EvCameraMotionCtrl, 0x8000);
        evCam = eve;
    } else {
        eve = (StEvCameraCtrl *) Event_request(sizeof(StEvCameraCtrl), EvCameraCtrl, 0x8000);
        evCam = eve;
    }

    if (eve) {
        pEvent->triger_type |= 0x400;
        eve->met_ev = pEvent;
        eve->timer = pEvent->camera_mode_time;

        eve->rot_spd = (pEvent->camera_end_rad - pEvent->camera_start_rad) / pEvent->camera_mode_time;
        if (pEvent->crane_length > 0.0f) {
            eve->dist_spd = (pEvent->crane_length - gCameraCraneDist) / pEvent->camera_mode_time;
        } else {
            eve->dist_spd = pEvent->crane_length;
        }
        if (pEvent->crane_height != 0.0f) {
            eve->height_spd = (pEvent->crane_height - gCameraCraneYpos) / pEvent->camera_mode_time;
        } else {
            eve->height_spd = pEvent->crane_height;
        }

        gCameraMode = EventCameraMode[pEvent->camera_type][0];
        gCameraModeSub = EventCameraMode[pEvent->camera_type][1];
    }

    return eve;
}

/*
================
SG_check_Event

Checks the scene's events for an eligible trigger whose radius contains pos, starting its camera event and keyframe animation if configured.
Returns the index of the first triggered event, or -1 if none triggers.
================
*/
int SG_check_Event(StSG *ptSG, StVector4 *pos)
{
    int ii;
    StMet *met;
    StMEvent *pEvent;
    float vec[3];

    met = &ptSG->tMet;
    pEvent = met->pEvent;

    for (ii = 0; ii < met->pHd->num_node; ii++) {
        if (pEvent[ii].triger_type & 0x600) {
            continue;
        }
        if (pEvent[ii].triger_type & 0x100) {
            if ((pEvent[ii].triger_type & 0x4) == 0) {
                continue;
            }
        }

        vec[0] = pEvent[ii].pos.x;
        vec[1] = pEvent[ii].pos.y;
        vec[2] = pEvent[ii].pos.z;

        if (vecDistance(vec, pos) < pEvent[ii].event_r) {
            if (pEvent[ii].event_type & 0x1) {
                if (evCam) {
                    evCam->timer = 0;
                }
                SG_openCameraEvent(&pEvent[ii]);
            }
            if (pEvent[ii].kf_id >= 0) {
                SG_openKfaEvent(ptSG, ii);
            }

            return ii;
        }
    }

    return -1;
}

/*
================
SG_check_Event2

Checks the scene's events against the midpoint of pos1 and pos2 with each event's trigger radius extended by rr,
starting the camera event and keyframe animation of the first event that triggers.
Returns the index of the triggered event, or -1 if none triggers.
================
*/
int SG_check_Event2(StSG *ptSG, StVector4 *pos1, StVector4 *pos2, float rr)
{
    int ii;
    StMet *met;
    StMEvent *pEvent;
    float vec[3];
    StVector4 pos;

    met = &ptSG->tMet;
    pEvent = met->pEvent;

    pos.x = (pos1->x + pos2->x) * 0.5f;
    pos.y = (pos1->y + pos2->y) * 0.5f;
    pos.z = (pos1->z + pos2->z) * 0.5f;

    for (ii = 0; ii < met->pHd->num_node; ii++) {
        if (pEvent[ii].triger_type & 0x600) {
            continue;
        }
        if (pEvent[ii].triger_type & 0x100) {
            if ((pEvent[ii].triger_type & 0x4) == 0) {
                continue;
            }
        }

        vec[0] = pEvent[ii].pos.x;
        vec[1] = pEvent[ii].pos.y;
        vec[2] = pEvent[ii].pos.z;

        if (vecDistance(vec, &pos) < pEvent[ii].event_r + rr) {
            if (pEvent[ii].event_type & 0x1) {
                if (evCam) {
                    evCam->timer = 0;
                }
                SG_openCameraEvent(&pEvent[ii]);
            }
            if (pEvent[ii].kf_id >= 0) {
                SG_openKfaEvent(ptSG, ii);
            }

            return ii;
        }
    }

    return -1;
}

/*
================
SG_reset_event

Clears the active camera-event flag on every event entry in the scene
================
*/
void SG_reset_event(StSG *ptSG)
{
    int ii;
    StMet *met;
    StMEvent *pEvent;

    met = &ptSG->tMet;
    pEvent = met->pEvent;
    for (ii = 0; ii < met->pHd->num_node; ii++, pEvent++) {
        pEvent->triger_type &= ~0x400;
    }
}

/*
================
SG_reset_kfobj

Resets every animated scene object referenced by type-1 tracks across all keyframe packs in the scene
================
*/
void SG_reset_kfobj(StSG *ptSG)
{
    int ii;
    int kk;
    StMKF mkf;
    StKfa *pKfa;

    for (ii = 0; ii < ptSG->tPackKF.num; ii++) {
        MKF_init(&mkf, Pack_getAt(&ptSG->tPackKF, ii));
        if (!mkf.pKfa) {
            continue;
        }
        for (kk = 0; kk < mkf.pHd->block; kk++) {
            pKfa = &mkf.pKfa[kk];
            if (pKfa->ptHd->obj_type == 1) {
                Kfa_reset(pKfa, &ptSG->obj[pKfa->ptHd->kf_obj_id]);
            }
        }
        MKF_destroy(&mkf);
    }
}

/*
================
SG_setDefaultLight

Applies the scene file's default directional lights (up to three), point lights (up to two) and ambient light (at most one)
to the default graphics context
================
*/
void SG_setDefaultLight(StSG *ptSG)
{
    int ii;
    StVector4 v4;
    int nl_cnt;
    int amb_cnt;
    int pl_cnt;
    StScnLight *light;

    light = ptSG->tScnf.light;
    nl_cnt = pl_cnt = amb_cnt = 0;
    for (ii = 0; ii < ptSG->tScnf.hd.num_light; ii++, light++) {
        if (light->light_type == 0 && nl_cnt < 3) {
            v4 = qtRotateVector(light->qrot, v4_light);
            SetNLight(&pDefaultGC->light, nl_cnt, v4.x, v4.y, v4.z);
            SetNLightCol(&pDefaultGC->light, nl_cnt++, light->color.x, light->color.y, light->color.z);
        } else if (light->light_type == 1 && pl_cnt < 2) {
            SetPLightPos(&pDefaultGC->light, pl_cnt, light->pos.x, light->pos.y, light->pos.z);
            SetPLightCol(&pDefaultGC->light, pl_cnt++, light->color.x, light->color.y, light->color.z);
        } else if (light->light_type == 2 && amb_cnt < 1) {
            amb_cnt++;
            SetAmbient(&pDefaultGC->light, light->color.x, light->color.y, light->color.z, 1.0f);
        }
    }
}

/*
================
SG_setDefaultCamera

Applies the scene file's default camera position, rotation and field of view to the default graphics context if the scene defines a camera
================
*/
void SG_setDefaultCamera(StSG *ptSG)
{
    if (ptSG->tScnf.hd.num_camera != 0) {
        pDefaultGC->camera.pos.x = ptSG->tScnf.camera->pos.x;
        pDefaultGC->camera.pos.y = ptSG->tScnf.camera->pos.y;
        pDefaultGC->camera.pos.z = ptSG->tScnf.camera->pos.z;
        pDefaultGC->camera.rot = ptSG->tScnf.camera->qrot;
        pDefaultGC->camera.viewangle = ptSG->tScnf.camera->view_angle;
    }
}

/*
================
SG_unifyNormal

Averages vertex normals across shared positions for reflective objects in the scene so reflections look smooth across seams.
Allocates a temporary normal dictionary sized to all reflective vertices, computes and writes back the unified normals,
then clears the cached object transforms.
================
*/
void SG_unifyNormal(StSG *ptSG)
{
    StScn *scn;
    int ii;
    int num_reflect_vert;
    StNormalSort *ptNSort;
    int num_nsort;

    num_reflect_vert = 0;
    SG_calc_clear(ptSG);
    for (ii = 0; ii < ptSG->num_obj; ii++) {
        scn = &ptSG->tScnf.data[ii];
        if (scn->flag & 0xC0) {
            num_reflect_vert += Vu1obj_getNumVertex(Pack_getAt(&ptSG->tPack3D, scn->my_id));
        }
    }
    if (num_reflect_vert == 0) {
        return;
    }

    ptNSort = Qalloc(sizeof(StNormalSort) * num_reflect_vert);
    num_nsort = 0;
    for (ii = 0; ii < ptSG->num_obj; ii++) {
        scn = &ptSG->tScnf.data[ii];
        if (scn->flag & 0xC0) {
            SG_calc_obj(ptSG, ii);
            num_nsort += Vu1obj_addNormalDic(Pack_getAt(&ptSG->tPack3D, scn->my_id),
                    (StMatrix *) Obj3D_getLocalWorldMatrix(&ptSG->obj[ii]), ptNSort, num_nsort);
            if (num_nsort > num_reflect_vert) {
                break;
            }
        }
    }

    Vu1obj_calcNormalDic(ptNSort, num_nsort);
    Vu1obj_setNormalDicReset();
    for (ii = 0; ii < ptSG->num_obj; ii++) {
        scn = &ptSG->tScnf.data[ii];
        if (scn->flag & 0xC0) {
            Vu1obj_setNormalDic(Pack_getAt(&ptSG->tPack3D, scn->my_id),
                    (StMatrix *) Obj3D_getLocalWorldMatrix(&ptSG->obj[ii]), ptNSort, num_nsort);
        }
    }

    Qfree(ptNSort);
    SG_calc_clear(ptSG);
}

/*
================
SG_createLight

Allocates and initialises the scene's light setting with room for num_plight point lights, freeing any previous allocation first
================
*/
void SG_createLight(StSG *ptSG, int num_plight)
{
    if (ptSG->light_setting) {
        Qfree(ptSG->light_setting);
    }
    ptSG->light_setting = Qalloc(sizeof(StLightSetting));
    LightSetting_create(ptSG->light_setting, num_plight);
}

/*
================
SG_createShadowmap

Initialises the scene's shadow map in the given mode, destroying any existing shadow map first
================
*/
void SG_createShadowmap(StSG *ptSG, int mode)
{
    if (ptSG->shadowmap.make[0]) {
        ShadowMap_destroy(&ptSG->shadowmap);
    }
    ShadowMap_init(&ptSG->shadowmap, mode);
}

/*
================
SG_drawShadow2BG

Renders the scene's shadow map from the chosen directional light in gc and projects it onto the background scene ptSGBG.
Does nothing if drawing is stopped on ptSG.
================
*/
void SG_drawShadow2BG(StSG *ptSG, StSG *ptSGBG, StGC *gc, int light, float shadowobj_size, float map_sphere)
{
    StVector4 lt_pos;
    StVector4 vec;

    if (ptSG->force_draw_stop) {
        return;
    }

    lt_pos.x = ptSG->obj->pos.x;
    lt_pos.y = ptSG->obj->pos.y - 100.0f;
    lt_pos.z = ptSG->obj->pos.z;

    sceVu0ScaleVector(&vec.x, gc->light.fvNLight[light], map_sphere * -0.2f);
    sceVu0AddVector(&lt_pos.x, &lt_pos.x, &vec.x);

    ShadowMap_make(&ptSG->shadowmap, *(StVector4 *) gc->light.fvNLight[light], lt_pos, shadowobj_size, map_sphere);

    SG_draw_shadowmap(ptSG, &ptSG->shadowmap, &gc->view_clip);
    ShadowMap_draw(&ptSG->shadowmap, &gc->fw);
    SG_draw_shadowmap(ptSGBG, &ptSG->shadowmap, &gc->view_clip);
    ShadowMap_end(&ptSG->shadowmap);
}

/*
================
SG_drawShadow2BG_ez

Queues the shadow lighting table and then renders the scene's shadow map onto the background scene ptSGBG from the chosen directional light in gc.
Does nothing if drawing is stopped on ptSG.
================
*/
void SG_drawShadow2BG_ez(StSG *ptSG, StSG *ptSGBG, StGC *gc, int light, float shadowobj_size, float map_sphere)
{
    StVector4 lt_pos;
    StVector4 vec;

    if (ptSG->force_draw_stop) {
        return;
    }

    Vif1_entryDmaRef(&tVifLtShadow, 13);

    lt_pos.x = ptSG->obj->pos.x;
    lt_pos.y = ptSG->obj->pos.y - 100.0f;
    lt_pos.z = ptSG->obj->pos.z;

    sceVu0ScaleVector(&vec.x, gc->light.fvNLight[light], map_sphere * -0.2f);
    sceVu0AddVector(&lt_pos.x, &lt_pos.x, &vec.x);

    ShadowMap_make(&ptSG->shadowmap, *(StVector4 *) gc->light.fvNLight[light], lt_pos, shadowobj_size, map_sphere);

    SG_draw_shadowmap(ptSG, &ptSG->shadowmap, &gc->view_clip);
    ShadowMap_draw(&ptSG->shadowmap, &gc->fw);
    SG_draw_shadowmap(ptSGBG, &ptSG->shadowmap, &gc->view_clip);
    ShadowMap_end(&ptSG->shadowmap);
}

/*
================
SG_resetObj3D

Resets one 3D object's position, scale and normalised rotation back to its initial values from the scene file
================
*/
static void SG_resetObj3D(StSG *ptSG, int obj_id)
{
    StObj3D *obj;
    StScn *scn;

    obj = &ptSG->obj[obj_id];
    scn = &ptSG->tScnf.data[obj_id];

    obj->pos = scn->pos;
    obj->scale = scn->scale;
    obj->qrot = qtNormalize(scn->qrot);
}

/*
================
SG_reset

Resets every 3D object in the scene back to its initial position, scale and rotation from the scene file
================
*/
void SG_reset(StSG *ptSG)
{
    int ii;

    for (ii = 0; ii < ptSG->num_obj; ii++) {
        SG_resetObj3D(ptSG, ii);
    }
}

/*
================
setAnimFlagParent

Checks whether obj or any of its parent objects in the scene hierarchy is marked as animated.
Returns the animation flag (0x10000000) if one is found, or 0 if none is animated.
================
*/
int setAnimFlagParent(StObj3D *obj)
{
    if (!obj->oya_obj) {
        return obj->flag & 0x10000000;
    }
    if (obj->flag & 0x10000000) {
        return 0x10000000;
    }

    return setAnimFlagParent(obj->oya_obj);
}

/*
================
SG_setAnimFlag

Marks every scene object targeted by a keyframe animation in the scene as animated.
Propagates the flag to child objects whose ancestors are animated so partial transform updates include them.
================
*/
void SG_setAnimFlag(StSG *sg)
{
    int kfa_max;
    int ii;
    int kk;
    StMKF mkf;

    kfa_max = SG_getAnimNum(sg);
    for (ii = 0; ii < kfa_max; ii++) {
        MKF_init(&mkf, SG_getAnimFile(sg, ii));
        for (kk = 0; kk < mkf.pHd->block; kk++) {
            if (mkf.pKfa[kk].ptHd->obj_type == 1) {
                sg->obj[mkf.pKfa[kk].ptHd->kf_obj_id].flag |= 0x10000000;
            }
        }
        MKF_destroy(&mkf);
    }

    for (ii = 0; ii < sg->num_obj; ii++) {
        if ((sg->obj[ii].flag & 0x10000000) == 0) {
            sg->obj[ii].flag |= setAnimFlagParent(&sg->obj[ii]);
        }
    }
}
