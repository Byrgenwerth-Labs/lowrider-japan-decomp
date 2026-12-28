// mkf.c -- animations of models and their objects, from keys

#include "common.h"

/*
================
MKF_init

Prepares a model animation that is in the memory: a table of its parts, one StKfa for each, and the last frame of all
================
*/
void MKF_init(StMKF *mkf, void *data)
{
    int *tbl_ptr = (int *) (data + sizeof(StMkfHd));
    int ii;
    void *data_top;

    mkf->pHd = data;
    mkf->pKfa = Qalloc(mkf->pHd->block * sizeof(StKfa));
    data_top = data + sizeof(StMkfHd) + mkf->pHd->block * 4;
    MKF_resetAnim(mkf);

    mkf->end_frame = 0;
    for (ii = 0; ii < mkf->pHd->block; ii++) {
        Kfa_init(&mkf->pKfa[ii], data_top);
        if (mkf->pKfa[ii].ptHd->end_frame > mkf->end_frame) {
            mkf->end_frame = mkf->pKfa[ii].ptHd->end_frame;
        }
        data_top += tbl_ptr[ii];
    }
}

/*
================
MKF_resetAnim

Goes back to the first frame of a model animation
================
*/
void MKF_resetAnim(StMKF *mkf)
{
    int ii;

    mkf->frame = 0;
    for (ii = 0; ii < mkf->pHd->block; ii++) {
        Kfa_resetAnim(&mkf->pKfa[ii]);
    }
}

/*
================
MKF_destroy

Frees the parts of a model animation, but not its data
================
*/
void MKF_destroy(StMKF *mkf)
{
    if (mkf->pKfa) {
        Qfree(mkf->pKfa);
    }
    mkf->pKfa = NULL;
}

/*
================
Kfa_init

Prepares the animation of one object: its keys stand one kind after the other behind their head
================
*/
void Kfa_init(StKfa *ptKf, void *data)
{
    ptKf->ptHd = data;
    ptKf->pos = data + sizeof(StKfHd);
    ptKf->rot = (StKfRot *) (ptKf->pos + ptKf->ptHd->pos_keys);
    ptKf->scale = (StKfScale *) (ptKf->rot + ptKf->ptHd->rot_keys);
    ptKf->color = (StKfColor *) (ptKf->scale + ptKf->ptHd->scale_keys);
    ptKf->lens = (StKfLens *) (ptKf->color + ptKf->ptHd->color_keys);
    ptKf->target = (StKfTarget *) (ptKf->lens + ptKf->ptHd->lens_keys);
    ptKf->event = (StKfEvent *) (ptKf->target + ptKf->ptHd->target_keys);
    Kfa_resetAnim(ptKf);
}

/*
================
Kfa_resetAnim

Goes back to the first key of every kind
================
*/
void Kfa_resetAnim(StKfa *ptKf)
{
    ptKf->idx_pos = 0;
    ptKf->idx_rot = 0;
    ptKf->idx_scale = 0;
    ptKf->idx_target = 0;
    ptKf->idx_color = 0;
    ptKf->idx_lens = 0;
    ptKf->idx_event = 0;
}

/*
================
Kfa_play_pos

Works out the place of an object in a frame, between the two keys around it. A frame without such keys changes nothing. The frames have to go up one after
the other: only one key is left behind each time.
================
*/
void Kfa_play_pos(StKfa *ptKf, int frame, StVector3 *obj_pos)
{
    StKfPos *pos;
    float kw;
    float aa;
    float bb;

    pos = &ptKf->pos[ptKf->idx_pos];
    if (frame < pos->key) {
        if (ptKf->idx_pos > 0) {
            ptKf->idx_pos--;
        }
    }

    if (ptKf->ptHd->pos_keys == 1) {
        pos = &ptKf->pos[ptKf->idx_pos];
        obj_pos->x = pos->vx;
        obj_pos->y = pos->vy;
        obj_pos->z = pos->vz;
    } else if (ptKf->idx_pos < ptKf->ptHd->pos_keys - 1) {
        pos = &ptKf->pos[ptKf->idx_pos];
        if (frame >= pos->key && frame <= pos[1].key) {
            kw = pos[1].key - pos->key;
            aa = frame - pos->key;
            bb = pos[1].key - frame;
            obj_pos->x = (pos->vx * bb + pos[1].vx * aa) / kw;
            obj_pos->y = (pos->vy * bb + pos[1].vy * aa) / kw;
            obj_pos->z = (pos->vz * bb + pos[1].vz * aa) / kw;
            if (frame == pos[1].key) {
                ptKf->idx_pos++;
            }
        }
    }
}

/*
================
Kfa_getNextPos

Returns the key behind a frame, or NULL if there is none. An object with a single key has that one always.
================
*/
StKfPos *Kfa_getNextPos(StKfa *ptKf, int frame)
{
    StKfPos *pos;

    if (ptKf->ptHd->pos_keys == 1) {
        return ptKf->pos;
    }
    if (ptKf->idx_pos < ptKf->ptHd->pos_keys - 1) {
        pos = &ptKf->pos[ptKf->idx_pos];
        if (frame >= pos->key && frame <= pos[1].key) {
            return &pos[1];
        }
    }
    return NULL;
}

/*
================
Kfa_getPos

Returns the key that stands ofs places behind the present one, or the first or the last if there aren't so many. frame isn't used.
================
*/
StKfPos *Kfa_getPos(StKfa *ptKf, int frame, int ofs)
{
    int idx;

    idx = ptKf->idx_pos + ofs;
    if (idx < 0) {
        idx = 0;
    }
    if (idx >= ptKf->ptHd->pos_keys) {
        idx = ptKf->ptHd->pos_keys - 1;
    }
    return &ptKf->pos[idx];
}

/*
================
Kfa_play_qrot

Works out the rotation of an object in a frame, as Kfa_play_pos() does with its place. Returns whether there were keys for it.
================
*/
int Kfa_play_qrot(StKfa *ptKf, int frame, StQuat *obj_rot)
{
    StKfRot *rot;
    float kw;
    float aa;
    StQuat r1;
    StQuat r2;

    if (ptKf->ptHd->rot_keys <= 0) {
        return 0;
    }

    rot = &ptKf->rot[ptKf->idx_rot];
    if (frame < rot->key) {
        if (ptKf->idx_rot > 0) {
            ptKf->idx_rot--;
        }
    }
    if (ptKf->idx_rot < ptKf->ptHd->rot_keys - 1) {
        rot = &ptKf->rot[ptKf->idx_rot];
        if (frame >= rot->key && frame <= rot[1].key) {
            kw = rot[1].key - rot->key;
            aa = frame - rot->key;
            r1.x = rot->x;
            r1.y = rot->y;
            r1.z = rot->z;
            r1.w = rot->w;
            r2.x = rot[1].x;
            r2.y = rot[1].y;
            r2.z = rot[1].z;
            r2.w = rot[1].w;
            *obj_rot = qtSlerp(r1, r2, aa / kw);
            *obj_rot = qtNormalize(*obj_rot);
            if (frame == rot[1].key) {
                ptKf->idx_rot++;
            }
            return 1;
        }
    }
    return 0;
}

/*
================
Kfa_play_color

Works out the colour of a light in a frame, as Kfa_play_pos() does with a place
================
*/
void Kfa_play_color(StKfa *ptKf, int frame, float *store_col)
{
    StKfColor *kf_col;
    float kw;
    float aa;
    float bb;

    if (ptKf->ptHd->color_keys > 0) {
        kf_col = &ptKf->color[ptKf->idx_color];
        if (frame < kf_col->key) {
            if (ptKf->idx_color > 0) {
                ptKf->idx_color--;
            }
        }

        if (ptKf->idx_color < ptKf->ptHd->color_keys - 1) {
            kf_col = &ptKf->color[ptKf->idx_color];
            if (frame >= kf_col->key && frame <= kf_col[1].key) {
                kw = kf_col[1].key - kf_col->key;
                aa = frame - kf_col->key;
                bb = kf_col[1].key - frame;
                store_col[0] = (kf_col->rr * bb + kf_col[1].rr * aa) / kw;
                store_col[1] = (kf_col->gg * bb + kf_col[1].gg * aa) / kw;
                store_col[2] = (kf_col->bb * bb + kf_col[1].bb * aa) / kw;
                if (frame == kf_col[1].key) {
                    ptKf->idx_color++;
                }
            }
        }
    }
}

/*
================
Kfa_play_lens

Works out the angle of a camera's view in a frame, as Kfa_play_pos() does with a place
================
*/
void Kfa_play_lens(StKfa *ptKf, int frame, float *store_lens)
{
    StKfLens *kf_lens;
    float kw;
    float aa;
    float bb;

    kf_lens = &ptKf->lens[ptKf->idx_lens];
    if (frame < kf_lens->key) {
        if (ptKf->idx_lens > 0) {
            ptKf->idx_lens--;
        }
    }

    if (ptKf->idx_lens < ptKf->ptHd->lens_keys - 1) {
        kf_lens = &ptKf->lens[ptKf->idx_lens];
        if (frame >= kf_lens->key && frame <= kf_lens[1].key) {
            kw = kf_lens[1].key - kf_lens->key;
            aa = frame - kf_lens->key;
            bb = kf_lens[1].key - frame;
            *store_lens = (kf_lens->rad * bb + kf_lens[1].rad * aa) / kw;
            if (frame == kf_lens[1].key) {
                ptKf->idx_lens++;
            }
        }
    }
}

/*
================
Kfa_play

Moves, turns and scales an object as its animation has it in a frame
================
*/
void Kfa_play(StKfa *ptKf, int frame, StObj3D *obj)
{
    StKfScale *scale;
    float kw;
    float aa;
    float bb;

    Kfa_play_pos(ptKf, frame, &obj->pos);
    Kfa_play_qrot(ptKf, frame, &obj->qrot);

    if (ptKf->idx_scale < ptKf->ptHd->scale_keys - 1) {
        scale = &ptKf->scale[ptKf->idx_scale];
        if (frame < scale->key) {
            if (ptKf->idx_scale > 0) {
                ptKf->idx_scale--;
                scale = &ptKf->scale[ptKf->idx_scale];
            }
        }

        if (frame >= scale->key && frame <= scale[1].key) {
            kw = scale[1].key - scale->key;
            aa = frame - scale->key;
            bb = scale[1].key - frame;
            Obj3D_set_objScale(obj, (scale->x * bb + scale[1].x * aa) / kw, (scale->y * bb + scale[1].y * aa) / kw, (scale->z * bb + scale[1].z * aa) / kw);
            if (frame == scale[1].key) {
                ptKf->idx_scale++;
            }
        }
    }
}

/*
================
Kfa_reset

Puts an object where its animation begins
================
*/
void Kfa_reset(StKfa *ptKf, StObj3D *obj)
{
    if (ptKf->ptHd->pos_keys) {
        obj->pos.x = ptKf->pos[0].vx;
        obj->pos.y = ptKf->pos[0].vy;
        obj->pos.z = ptKf->pos[0].vz;
    }
    if (ptKf->ptHd->scale_keys) {
        obj->qrot.x = ptKf->rot[0].x;    // BUG: asked whether there are keys for the size, not for the rotation
        obj->qrot.y = ptKf->rot[0].y;
        obj->qrot.z = ptKf->rot[0].z;
        obj->qrot.w = ptKf->rot[0].w;
        Obj3D_set_objScale(obj, ptKf->scale[0].x, ptKf->scale[0].y, ptKf->scale[0].z);
    }
}
