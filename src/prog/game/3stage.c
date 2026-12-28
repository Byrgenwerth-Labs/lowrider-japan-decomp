// 3stage.c -- what lives on a stage: the points where effects begin, animations, the crowd, the lens flare, and what the announcer says

#include "common.h"
#include "baselib/sysv/sg.h"

StEfxStage tEfx;
int gGameUp;
StEvEfxAnim *evEfxAnim[32];
static int heart_cnt;
StEfxStage *pDefault_Efx;
StEfxPnt *pEfxAA;
StSprite spr_lens[16];
static StVector4 LF_oldPos;
static StMCque tQue;

/*
================
EfxPnt_create

Collects the stage objects whose scene object type is at least 256 and within [min, max] into a table owned by pnt.
Returns how many objects were found, or 0 if none matched or allocation failed.
================
*/
int EfxPnt_create(StEfxPnt *pnt, StSG *stage, int min, int max)
{
    int ii;
    StScn *scn = stage->tScnf.data;
    int effect_obj_cnt;

    pnt->num = 0;
    for (ii = 0; ii < stage->num_obj; ii++) {
        if (scn[ii].object_type >= 256) {
            if (scn[ii].object_type >= min && scn[ii].object_type <= max) {
                pnt->num++;
            }
        }
    }

    if (pnt->num <= 0) {
        return 0;
    }

    pnt->tbl = Qalloc(pnt->num * sizeof(StEfxObj));
    if (!pnt->tbl) {
        pnt->num = 0;
        return 0;
    }

    effect_obj_cnt = 0;
    for (ii = 0; ii < stage->num_obj; ii++) {
        if (scn[ii].object_type >= 256) {
            if (scn[ii].object_type >= min && scn[ii].object_type <= max) {
                pnt->tbl[effect_obj_cnt].id = ii;
                pnt->tbl[effect_obj_cnt].type = scn[ii].object_type - 256;
                effect_obj_cnt++;
            }
        }
    }

    return pnt->num;
}

/*
================
Efx_mask_objs

Hides every stage object whose scene object type is at least 256 and within [min, max]
================
*/
void Efx_mask_objs(StSG *sg, int min, int max)
{
    int ii;
    StScn *scn = sg->tScnf.data;

    for (ii = 0; ii < sg->num_obj; ii++) {
        if (scn[ii].object_type >= 256) {
            if (scn[ii].object_type >= min && scn[ii].object_type <= max) {
                sg->obj[ii].flag |= 0x10;
            }
        }
    }
}

/*
================
EfxPnt_destroy

Frees the object table held by pnt and clears its count
================
*/
void EfxPnt_destroy(StEfxPnt *pnt)
{
    if (pnt->tbl) {
        Qfree(pnt->tbl);
    }
    pnt->tbl = NULL;
    pnt->num = 0;
}

/*
================
EfxPnt_getRandamID

Picks a random stage object index from pnt, or -1 if the table is empty
================
*/
int EfxPnt_getRandamID(StEfxPnt *pnt)
{
    if (pnt->num <= 0) {
        return -1;
    }

    return pnt->tbl[rand() % pnt->num].id;
}

// the first and the last type of the objects in each group of points
int efx_id[7][2] = {
    { 256, 258 },    // the crowd
    { 259, 261 },    // the rubbish that it throws
    { 262, 262 },    // smoke
    { 263, 264 },
    { 265, 265 },
    { 266, 266 },
    { 256, 257 }     // those in the crowd that move
};

/*
================
EfxStage_create

Sets up the stage's effect point tables, effect animations, animated audience objects and announcer voice queue.
In training mode it hides the audience objects on the stage. Returns a non-zero flag on success, or 0 if sg is NULL.
================
*/
int EfxStage_create(StEfxStage *efx, StSG *sg, StSG *sg_aa)
{
    int ii;

    gGameUp = 0;
    heart_cnt = 0;
    Vibe_ctrl_init();

    memset(efx, 0, sizeof(StEfxStage));
    efx->sg_bg = sg;
    if (!sg) {
        return 0;
    }
    efx->sg_aa = sg_aa;

    for (ii = 0; ii < 7; ii++) {
        EfxPnt_create(&efx->efxpnt[ii], sg, efx_id[ii][0], efx_id[ii][1]);
    }

    efx->num_effect_mkf = sg->tPackKF.num - 6;
    efx->flag |= 0x1;
    EfxAnimInit();

    efx->num_aa_type = sg_aa->num_obj >> 2;
    efx->num_aa_obj = sg_aa->num_obj;
    efx->num_bg_aa_obj = efx->efxpnt[6].num;
    EfxStage_randamAtatch_AA(efx);

    if (tTitleSaveGame.training_flag) {
        Efx_mask_objs(sg, efx_id[6][0], efx_id[6][1] + 1);
    }

    MC_open();

    return efx->flag;
}

/*
================
Efx_gameUp

Marks the current match as finished so running stage effects clean themselves up
================
*/
void Efx_gameUp(void)
{
    gGameUp = 1;
}

/*
================
EfxStage_destroy

Stops all stage effect animations, advances the event system five times so active effects finish,
and frees the stage's effect tables and announcer queue. Always returns 0.
================
*/
int EfxStage_destroy(StEfxStage *efx)
{
    int ii;

    EfxAnim_killAll();
    gGameUp = 1;
    Event();
    Event();
    Event();
    Event();
    Event();

    if (efx->flag & 0x1) {
        for (ii = 0; ii < 7; ii++) {
            EfxPnt_destroy(&efx->efxpnt[ii]);
        }
    }

    memset(efx, 0, sizeof(StEfxStage));
    MC_close();

    return efx->flag;
}

/*
================
EfxStage_getRandamPos

Returns the position of a random stage object from point group type, or a zero vector if that group is empty
================
*/
StVector3 EfxStage_getRandamPos(StEfxStage *efx, int type)
{
    int idx = EfxPnt_getRandamID(&efx->efxpnt[type]);

    if (idx < 0) {
        return (StVector3) { 0.0f, 0.0f, 0.0f };
    }

    return efx->sg_bg->obj[idx].pos;
}

/*
================
EfxStage_getRandamID

Picks a random stage object index from point group type, or -1 if that group is empty
================
*/
int EfxStage_getRandamID(StEfxStage *efx, int type)
{
    int idx = EfxPnt_getRandamID(&efx->efxpnt[type]);    // our name

    return idx;
}

/*
================
EfxStage_getNum

Returns how many stage objects are in point group type
================
*/
int EfxStage_getNum(StEfxStage *efx, int type)
{
    return efx->efxpnt[type].num;
}

/*
================
EfxStage_getPos

Returns the position of stage object idx, or a zero vector if idx is negative.
The type parameter is unused, and nothing in the game calls the function.
================
*/
StVector3 EfxStage_getPos(StEfxStage *efx, int type, int idx)
{
    if (idx < 0) {
        return (StVector3) { 0.0f, 0.0f, 0.0f };
    }

    return efx->sg_bg->obj[idx].pos;
}

/*
================
EfxAnimInit

Clears the table of active stage effect animations
================
*/
void EfxAnimInit(void)
{
    int ii;

    for (ii = 0; ii < 32; ii++) {
        evEfxAnim[ii] = NULL;
    }
}

/*
================
EfxAnim_isPlay

Returns the playback state of animation anim on scene sg, or 0 if no matching effect animation is active
================
*/
int EfxAnim_isPlay(StSG *sg, int anim)
{
    int ii;

    for (ii = 0; ii < 32; ii++) {
        if (evEfxAnim[ii]) {
            if (sg == evEfxAnim[ii]->sg && anim == evEfxAnim[ii]->anim) {
                return evEfxAnim[ii]->is_play;
            }
        }
    }

    return 0;
}

/*
================
EfxAnim_getMKF

Returns the keyframe animation state for animation anim on scene sg, or NULL if it is not active
================
*/
StMKF *EfxAnim_getMKF(StSG *sg, int anim)
{
    int ii;

    for (ii = 0; ii < 32; ii++) {
        if (evEfxAnim[ii]) {
            if (sg == evEfxAnim[ii]->sg && anim == evEfxAnim[ii]->anim) {
                return &evEfxAnim[ii]->mkf;
            }
        }
    }

    return NULL;
}

/*
================
EfxAnim_killEv

Stops and removes the active stage effect animation matching scene sg and anim.
Returns 1 if one was found, or 0 otherwise.
================
*/
int EfxAnim_killEv(StSG *sg, int anim)
{
    int ii;

    for (ii = 0; ii < 32; ii++) {
        if (evEfxAnim[ii]) {
            if (sg == evEfxAnim[ii]->sg && anim == evEfxAnim[ii]->anim) {
                MKF_destroy(&evEfxAnim[ii]->mkf);
                evEfxAnim[ii]->eve.flag = 0;
                evEfxAnim[ii] = NULL;
                return 1;
            }
        }
    }

    return 0;
}

/*
================
EfxAnim_killAll

Stops and removes every active stage effect animation. Always returns 0.
================
*/
int EfxAnim_killAll(void)
{
    int ii;

    for (ii = 0; ii < 32; ii++) {
        if (evEfxAnim[ii]) {
            MKF_destroy(&evEfxAnim[ii]->mkf);
            evEfxAnim[ii]->eve.flag = 0;
            evEfxAnim[ii] = NULL;
        }
    }

    return 0;
}

/*
================
EfxAnimStart

Registers ev in the first free slot of the active stage effect animation table.
Returns 1 if a slot was found, or 0 if the table is full.
================
*/
int EfxAnimStart(StEvEfxAnim *ev)
{
    int ii;

    for (ii = 0; ii < 32; ii++) {
        if (!evEfxAnim[ii]) {
            evEfxAnim[ii] = ev;
            return 1;
        }
    }

    return 0;
}

/*
================
EfxAnimEnd

Removes ev from the table of active stage effect animations.
Returns 1 if it was found, or 0 otherwise.
================
*/
int EfxAnimEnd(StEvEfxAnim *ev)
{
    int ii;

    for (ii = 0; ii < 32; ii++) {
        if (evEfxAnim[ii] == ev) {
            evEfxAnim[ii] = NULL;
            return 1;
        }
    }

    return 0;
}

/*
================
EvEfxAnimExit

Event callback that waits out a finished stage effect animation's countdown, then frees its animation data and ends the event.
Cleans up immediately once the match ends, and pauses its countdown while the game is paused.
================
*/
void EvEfxAnimExit(StEvEfxAnim *ev)
{
    if (gGameUp) {
        MKF_destroy(&ev->mkf);
        EfxAnimEnd(ev);
        ev->eve.flag = 0;
        return;
    }

    if (gPause) {
        return;
    }

    ev->timer--;
    if (ev->timer <= 0) {
        MKF_destroy(&ev->mkf);
        EfxAnimEnd(ev);
        ev->eve.flag = 0;
    }
}

/*
================
EvEfxAnim

Event callback that advances a stage effect animation each frame while the match is active and unpaused.
Loops until both its loop count and timer run out, or switches to EvEfxAnimExit when finished or forced to end.
================
*/
void EvEfxAnim(StEvEfxAnim *ev)
{
    int is_loop;

    if (gGameUp) {
        ev->is_play = 0;
        MKF_destroy(&ev->mkf);
        EfxAnimEnd(ev);
        ev->eve.flag = 0;
        return;
    }

    if (gPause) {
        return;
    }

    if (ev->force_end) {
        ev->is_play = 0;
        ev->eve.exe = EvEfxAnimExit;
        ev->timer = 2;
    }

    is_loop = ev->loop > 0;
    if (ev->timer > 0) {
        ev->timer--;
        is_loop = 1;
    }

    if (SG_play_kf(ev->sg, &ev->mkf, is_loop, 0)) {
        if (ev->loop > 0) {
            ev->loop--;
        }
        if (!is_loop) {
            ev->is_play = 0;
            ev->eve.exe = EvEfxAnimExit;
            ev->timer = 5;
        }
    }
}

/*
================
ReqEfxAnimLauncher

Requests an event to play animation anim on scene sg for the given loop count and timer, and steps it once immediately.
Returns the event, or NULL if paused, the match has ended, anim is out of range, the animation is already playing, or allocation fails.
================
*/
StEvEfxAnim *ReqEfxAnimLauncher(StSG *sg, int anim, int loop, int max_time)
{
    StEvEfxAnim *ev;

    if (gPause) {
        return NULL;
    }

    if (gGameUp) {
        return NULL;
    }

    if (anim >= sg->tPackKF.num) {
        return NULL;
    }

    if (EfxAnim_isPlay(sg, anim)) {
        return NULL;
    }

    ev = (StEvEfxAnim *) Event_request(sizeof(StEvEfxAnim), EvEfxAnim, 0x8000);
    if (ev) {
        ev->loop = loop;
        ev->timer = max_time;
        ev->anim = anim;
        ev->sg = sg;
        ev->is_play = 1;
        ev->force_end = 0;
        MKF_init(&ev->mkf, SG_getAnimFile(sg, anim));
        if (!EfxAnimStart(ev)) {
            MKF_destroy(&ev->mkf);
            EfxAnimEnd(ev);
            ev->eve.flag = 0;
        } else {
            ev->eve.exe(ev);
        }
    }

    return ev;
}

/*
================
EfxStage_ReqAnim

Starts effect animation anim on the stage's background scene and returns the new event, or NULL if it could not be started
================
*/
StEvEfxAnim *EfxStage_ReqAnim(StEfxStage *efx, int anim, int loop, int max_time)
{
    return ReqEfxAnimLauncher(efx->sg_bg, anim, loop, max_time);
}

// a stage, and the numbers of its animations that go on and on, counted from 1
int loop_stage[4][6] = {
    { 325, 9, 10, 11, -1, -1 },
    { 321, 7, 8, 9, -1, -1 },
    { 374, 9, -1, -1, -1, -1 },
    { 368, 7, 8, 10, -1, -1 }
};

/*
================
effect_anim_loop

Returns the loop count for stage effect animation anim on the currently selected stage:
9999 if it is listed as a looping effect in loop_stage, or 2 otherwise
================
*/
int effect_anim_loop(int anim)
{
    int ii;
    int kk;

    for (ii = 0; ii < 4; ii++) {
        if (loop_stage[ii][0] == tTitleSelect.stage) {
            for (kk = 1; kk < 6; kk++) {
                if (loop_stage[ii][kk] - 1 == anim) {
                    return 9999;
                }
            }
        }
    }

    return 2;
}

/*
================
EfxStage_LauchStageEffect

Starts all stage effect animations on efx, using a long timer for effects that loop on the current stage
================
*/
void EfxStage_LauchStageEffect(StEfxStage *efx)
{
    int ii;
    int loop_cnt;
    int max_time;

    for (ii = 0; ii < efx->num_effect_mkf; ii++) {
        loop_cnt = effect_anim_loop(ii + 6);
        max_time = 30;
        if (loop_cnt > 2) {
            max_time = 9999;
        }
        ReqEfxAnimLauncher(efx->sg_bg, ii + 6, loop_cnt, max_time);
    }
}

/*
================
EvEfxAA

Event callback that animates a single background audience member through good, bad or idle poses until its timer runs out.
Pauses while the game is paused and ends immediately once the match finishes.
================
*/
void EvEfxAA(StEvAA *ev)
{
    int anim_good[4] = { 0, 3, 1, 3 };
    int anim_bad[4] = { 0, 3, 2, 3 };
    int anim;

    if (gPause) {
        return;
    }

    if (gGameUp) {
        ev->eve.flag = 0;
        return;
    }

    if (rand() & 1) {
        ev->a_time++;
    }
    anim = ev->a_time >> 3;

    ev->time--;
    if (ev->time < 0) {
        ev->eve.flag = 0;
        pEfxAA->tbl[ev->obj].efx_mode = 0;
        return;
    }

    if (ev->mode == 0) {
        EfxStage_setAnim_AADB(pDefault_Efx, ev->obj, anim_bad[(anim >> 1) % 2]);
    } else if (ev->mode == 2) {
        EfxStage_setAnim_AADB(pDefault_Efx, ev->obj, anim_bad[anim % 4]);
    } else {
        EfxStage_setAnim_AADB(pDefault_Efx, ev->obj, anim_good[anim % 4]);
    }
}

/*
================
ReqEvAA

Starts an audience animation event for background audience object obj in the given mode unless the game is paused
================
*/
void ReqEvAA(int obj, int mode)
{
    StEvAA *ev;

    if (gPause) {
        return;
    }

    ev = (StEvAA *) Event_request(sizeof(StEvAA), EvEfxAA, 0x8000);    // BUG: not tested for NULL
    ev->time = 180;
    ev->a_time = 0;
    ev->mode = mode;
    ev->obj = obj;
    pEfxAA->tbl[ev->obj].efx_mode = 1;
}

/*
================
EfxStage_setAnim_AA

Switches background audience object aa_id to animation pose mode from the stage's audience scene.
Nothing in the game calls it: EfxStage_setAnim_AADB() does the same for both draw buffers.
================
*/
void EfxStage_setAnim_AA(StEfxStage *efx, int aa_id, int mode)
{
    StEfxPnt *pnt = &efx->efxpnt[6];
    int obj;

    if (aa_id >= efx->num_bg_aa_obj) {
        return;
    }

    obj = pnt->tbl[aa_id].efx_type * 4 + mode;
    Obj3D_changeVu1Obj(&efx->sg_bg->obj[pnt->tbl[aa_id].id], efx->sg_aa->obj[obj].pVu1Obj, efx->sg_aa->obj[obj].size);
}

/*
================
EfxStage_getNumAAObj

Returns the total number of audience pose objects in the stage's audience scene. Nothing in the game calls it.
================
*/
int EfxStage_getNumAAObj(StEfxStage *efx)
{
    return efx->num_aa_obj;
}

/*
================
EfxStage_getAAObj

Returns the audience object for audience type and animation pose anim from the stage's audience scene
================
*/
StObj3D *EfxStage_getAAObj(StEfxStage *efx, int type, int anim)
{
    int obj_id;

    obj_id = type * 4 + anim;
    return &efx->sg_aa->obj[obj_id];
}

/*
================
EfxStage_setAA_Obj3D

Replaces obj's 3D model with the audience pose for type and anim from the stage's audience scene
================
*/
void EfxStage_setAA_Obj3D(StEfxStage *efx, StObj3D *obj, int type, int anim)
{
    int obj_id;

    obj_id = type * 4 + anim;
    Obj3D_changeVu1ObjDB(obj, efx->sg_aa->obj[obj_id].pVu1Obj, efx->sg_aa->obj[obj_id].size);
}

/*
================
EfxStage_setAnim_AADB

Switches background audience object aa_id to animation pose mode from the stage's audience scene, updating both draw buffers
================
*/
void EfxStage_setAnim_AADB(StEfxStage *efx, int aa_id, int mode)
{
    StEfxPnt *pnt = &efx->efxpnt[6];
    int obj;

    if (aa_id >= efx->num_bg_aa_obj) {
        return;
    }

    obj = pnt->tbl[aa_id].efx_type * 4 + mode;
    Obj3D_changeVu1ObjDB(&efx->sg_bg->obj[pnt->tbl[aa_id].id], efx->sg_aa->obj[obj].pVu1Obj, efx->sg_aa->obj[obj].size);
}

/*
================
EfxStage_randamAnim

Tries up to six random idle background audience members and starts them playing anim_mode unless the game is paused
================
*/
void EfxStage_randamAnim(StEfxStage *efx, int anim_mode)
{
    int ii;
    int aa_id;    // our name

    if (gPause) {
        return;
    }

    if (efx->num_bg_aa_obj <= 0) {
        return;
    }

    for (ii = 0; ii < 6; ii++) {
        aa_id = rand() % efx->num_bg_aa_obj;
        if (pEfxAA->tbl[aa_id].efx_mode == 0) {
            ReqEvAA(aa_id, anim_mode);
        }
    }
}

/*
================
EfxStage_randamAtatch_AA

Randomly assigns an audience character type and initial pose to each background audience object on the stage,
and records efx as the default stage effect context
================
*/
void EfxStage_randamAtatch_AA(StEfxStage *efx)
{
    int ii;
    int face;
    int obj;
    StEfxPnt *pnt = &efx->efxpnt[6];
    int type;    // our name

    pEfxAA = pnt;
    pDefault_Efx = efx;
    for (ii = 0; ii < efx->num_bg_aa_obj; ii++) {
        type = rand() % efx->num_aa_type;
        face = rand() & 3;
        obj = type * 4 + face;
        efx->sg_bg->obj[pnt->tbl[ii].id].tex1_id = efx->sg_aa->obj[obj].tex1_id;
        efx->sg_bg->obj[pnt->tbl[ii].id].tex1_grp = efx->sg_aa->obj[obj].tex1_grp;
        pnt->tbl[ii].efx_type = type;
        pnt->tbl[ii].efx_mode = 0;
        Obj3D_changeVu1ObjDB(&efx->sg_bg->obj[pnt->tbl[ii].id], efx->sg_aa->obj[obj].pVu1Obj, efx->sg_aa->obj[obj].size);
    }
}

/*
================
LensFlareDisp

Draws a lens flare at screen position pos2d using the colour palette for mode and overall opacity alpha.
Enlarges the central glare when the light source is close to the screen centre, then places eight smaller
flare sprites along the line through the centre.
================
*/
void LensFlareDisp(StVector4 *pos2d, int alpha, int mode)
{
    int ii;
    int sz;
    float efx_rate[8] = { 0.17f, 0.68f, 0.31f, 0.42f, 1.23f, 0.81f, 0.78f, 2.0f };
    float efx_size[8] = { 1.0f, 6.26f, 1.31f, 3.2f, 1.13f, 5.01f, 2.1f, 8.0f };
    StRGBA8 Col[2] = {
        { 128, 128, 96, 0 },
        { 118, 118, 128, 0 }
    };
    int aaa;
    StVector2 lens_vec;
    StVector4 r1;
    StSprite *spr;
    float rate;
    int uu;
    int vv;
    int uv_sxy[4][2] = {
        { 0, 0 },
        { 128, 128 },
        { 0, 128 },
        { 128, 0 }
    };

    spr = spr_lens;
    lens_vec.x = -pos2d->x;
    lens_vec.y = -pos2d->y;

    Sprite_initEz(spr, 128, 7, 8);
    sz = 64;
    if (fabsf(pos2d->x) < 6.0f && fabsf(pos2d->y) < 8.0f) {
        sz = 1280;
        aaa = alpha >> 2;
    } else {
        aaa = alpha;
    }
    Sprite_setRGBA(spr, Col[mode].rr, Col[mode].gg, Col[mode].bb, aaa);
    Sprite_setRect(spr, pos2d->x - (sz >> 1), pos2d->y - (sz >> 2), sz, sz);
    Sprite_setUV(spr, 0, 0, 127, 127);
    Sprite_setZ(spr, 5000001);
    Sprite_entry(spr++);

    for (ii = 0; ii < 8; ii++, spr++) {
        rate = efx_rate[ii];
        if (ii & 2) {
            rate += fabsf(pos2d->x) * 0.003f - ii * 0.001f * fabsf(pos2d->y);
        }

        r1.x = pos2d->x + lens_vec.x * rate;
        r1.y = pos2d->y + lens_vec.y * rate;

        sz = efx_size[ii] * 32.0f;
        Sprite_initEz(spr, 128, 7, 8);
        r1.x -= sz >> 1;
        r1.y -= sz >> 2;
        Sprite_setRect(spr, r1.x, r1.y, sz, sz);
        Sprite_setRGBA(spr, Col[mode].rr, Col[mode].gg, Col[mode].bb, alpha >> 1);
        uu = uv_sxy[ii >> 1][0];
        vv = uv_sxy[ii >> 1][1];
        Sprite_setUV(spr, uu, vv, uu + 127, vv + 127);
        Sprite_setZ(spr, 0xFFFFD0);
        Sprite_entryZSort(spr);
    }
}

static int lens_flare_timer = 0;

/*
================
LensFlare_AF

Fades out the lens flare at its last screen position while the after-flare timer is still running
================
*/
void LensFlare_AF(int mode)
{
    lens_flare_timer--;
    if (lens_flare_timer > 0) {
        LensFlareDisp(&LF_oldPos, lens_flare_timer * 2, mode);
    }
}

/*
================
LensFlare

Projects directional light light onto the screen and draws a lens flare in colour mode if it lies within the central screen region.
Falls back to LensFlare_AF() to fade out any previous flare when the light is behind the camera or outside that region.
================
*/
void LensFlare(int light, int mode)
{
    StVector4 lt_pos;
    StVector4 r1;
    StVector4 pos2d;

    sceVu0ScaleVector(&lt_pos.x, pDefaultGC->light.fvNLight[light], -100000.0f);
    sceVu0ApplyMatrix(&r1.x, pDefaultGC->screen.fm_cameraview, &lt_pos.x);
    if (r1.w < 10.0f) {
        LensFlare_AF(mode);
        return;
    }

    sceVu0DivVector(&pos2d.x, &r1.x, r1.w);
    if (sceVu0ClipScreen(&pos2d.x)) {
        LensFlare_AF(mode);
        return;
    }

    pos2d.x -= 2048.0f;
    pos2d.y -= 2048.0f;

    if (fabsf(pos2d.x) > 256.0f || fabsf(pos2d.y) > 110.0f) {
        LensFlare_AF(mode);
        return;
    }

    LensFlareDisp(&pos2d, 64, mode);
    lens_flare_timer = 15;
    LF_oldPos = pos2d;
}

/*
================
EvHeartDisp

Event callback that animates a floating heart sprite and moves it under gravity until its timer expires or it drops below the cutoff height.
Keeps drawing the heart in place while the game is paused.
================
*/
void EvHeartDisp(StEvHeart *ev)
{
    int anim_tbl[5] = { 0, 1, 2, 1, 0 };
    int vv;    // our name

    if (!gPause) {
        ev->timer--;
        if (ev->timer <= 0 || ev->spr.pos.y > -80.0f) {
            ev->eve.flag = 0;
            return;
        }
        if (ev->timer & 1) {
            ev->anim++;
        }
        if (ev->anim >= 5) {
            ev->anim = 0;
        }

        ev->spd.y += 0.3f;
        if (ev->spd.y > 10.0f) {
            ev->spd.y = 10.0f;
        }
        ev->spr.pos.x += ev->spd.x;
        ev->spr.pos.y += ev->spd.y;
        ev->spr.pos.z += ev->spd.z;
    }

    vv = anim_tbl[ev->anim] * 32;
    Sprite_setUV(&ev->spr.sprite, 448, 352 + vv, 479, 383 + vv);
    Sprt3D_entry(&ev->spr);
}

/*
================
ReqHeart

Spawns a heart sprite event at pos that arcs toward a randomized point near the car's body
================
*/
void ReqHeart(StCAROBJ *ucar, StVector4 *pos)
{
    StEvHeart *ev;
    float *vec1;
    float *vec2;
    float rx;
    float rz;

    vec1 = (float *) GetEdgePositionOfCarobj(ucar, 4);
    vec2 = (float *) GetEdgePositionOfCarobj(ucar, 5);

    rx = rand() * (1.0f / RAND_MAX) * 50.0f;
    rz = rand() * (1.0f / RAND_MAX) * 60.0f;

    if (rand() & 1) {
        rz = -rz;
    }

    heart_cnt++;
    ev = (StEvHeart *) Event_request(sizeof(StEvHeart), EvHeartDisp, 0x8000);    // BUG: not tested for NULL
    ev->timer = 90;
    ev->anim = 0;
    ev->pos = *pos;
    ev->car_pos.x = (vec1[0] + vec2[0]) * 50.0f - 250.0f - rx;
    ev->car_pos.y = (vec1[1] + vec2[1]) * 50.0f;
    ev->car_pos.z = (vec1[2] + vec2[2]) * 50.0f + rz;

    ev->spd.x = ev->car_pos.x - pos->x;
    ev->spd.z = ev->car_pos.z - pos->z;
    ev->spd.x *= 0.012222221f;
    ev->spd.z *= 0.012222221f;
    ev->spd.y = -10.0f;

    Sprt3D_init(&ev->spr, 128, 5, (StVector3 *) pos, 70.0f, 0);
}

/*
================
MC_open

Resets the announcer voice queue to empty
================
*/
void MC_open(void)
{
    tQue.exe_idx = 0;
    tQue.tail_idx = 0;
    tQue.entry_cnt = 0;
    tQue.job_cnt = 0;
}

/*
================
MC_main

Periodically checks the announcer voice queue while unpaused and plays the next queued voice clip once the current one has finished
================
*/
void MC_main(void)
{
    if (gPause) {
        return;
    }

    tQue.job_cnt++;
    if (tQue.job_cnt < 9) {
        return;
    }

    tQue.job_cnt = 0;
    if (tQue.exe_idx == tQue.tail_idx) {
        return;
    }

    if (!IsPlayendGameMC()) {
        return;
    }

    PlayGameMC(tQue.que[tQue.exe_idx]);
    tQue.entry_cnt--;
    tQue.exe_idx++;
    if (tQue.exe_idx >= 32) {
        tQue.exe_idx = 0;
    }
}

/*
================
MC_req

Appends announcer voice clip type to the playback queue unless the game is paused
================
*/
void MC_req(int type)
{
    if (gPause) {
        return;
    }

    tQue.que[tQue.tail_idx] = type;
    tQue.tail_idx++;
    tQue.entry_cnt++;
    if (tQue.tail_idx >= 32) {
        tQue.tail_idx = 0;
    }
}

/*
================
MC_clear

Clears all pending announcer voice clips from the queue
================
*/
void MC_clear(void)
{
    tQue.exe_idx = 0;
    tQue.tail_idx = 0;
    tQue.job_cnt = 0;
    tQue.entry_cnt = 0;
}

/*
================
MC_close

Empties the announcer voice queue when closing the stage
================
*/
void MC_close(void)
{
    tQue.exe_idx = 0;
    tQue.tail_idx = 0;
    tQue.job_cnt = 0;
}

int good_voice[] = { 0x63F00, 0x63F01, 0x63F02, 0x63F03 };

/*
================
MC_randamGood

With a 1-in-16 chance, queues a positive announcer voice clip
================
*/
void MC_randamGood(void)
{
    int aa = rand();

    if (aa & 0xF) {
        return;
    }

    // BUG: aa & 3 is always 0 here because the low four bits are already zero
    MC_req(good_voice[aa & 3]);
}

int bad_voice[] = { 0x63F06, 0x63F07, 0x63F08, 0x63F09 };

/*
================
MC_randamBad

With a 1-in-16 chance, queues one of four negative announcer voice clips
================
*/
void MC_randamBad(void)
{
    int aa = rand();

    if (aa & 0xF) {
        return;
    }

    aa = (aa >> 4) & 3;
    MC_req(bad_voice[aa]);
}
