// 5anim.c -- reads out of the key frames of an animation how each part of a car moves in it

#include "common.h"

/*
================
GetMotionPartsNumToMKF

How many parts of an animation move or turn: those with keys for their place or their rotation
================
*/
int GetMotionPartsNumToMKF(StMKF *mkf)
{
    int blockCnt;
    int partsCount = 0;

    for (blockCnt = 0; blockCnt < mkf->pHd->block; blockCnt++) {
        if (mkf->pKfa[blockCnt].ptHd->pos_keys != 0 || mkf->pKfa[blockCnt].ptHd->rot_keys != 0) {
            partsCount++;
        }
    }
    return partsCount;
}

/*
================
LinerPointToPoint

A point on the line through `start` and `end`. Nothing in the game calls it.
================
*/
StVector3 LinerPointToPoint(StVector3 start, StVector3 end, float percent)
{
    StVector3 po;

    // BUG: the difference is the wrong way round, so the point moves away from `end`
    po.x = start.x + (start.x - end.x) * percent;
    po.y = start.y + (start.y - end.y) * percent;
    po.z = start.z + (start.z - end.z) * percent;
    return po;
}

/*
================
GetMotionPartsToMKF

Writes one entry of `motParts` for each part of an animation: which part of the car it is, when it begins to move, and its places and rotations at the start and at the end.
`loop` is set for a part that has turned by half a turn at the end. Returns the number of entries.
================
*/
int GetMotionPartsToMKF(StSG *pSg, StMKF *mkf, StMotionParts *motParts)
{
    int partsCount = 0;
    int blockCnt;
    StKfPos *kfPos;
    StKfRot *kfRot;

    for (blockCnt = 0; blockCnt < mkf->pHd->block; blockCnt++) {
        int loopCheck = 0;
        StKfa *kfa = &mkf->pKfa[blockCnt];
        StKfHd *kfhd = kfa->ptHd;
        StMotionParts *part = &motParts[partsCount];    // our name

        part->loop = 0;
        part->end_frame = kfhd->end_frame;
        part->flag = 0;
        part->parts_root = kfhd->root_obj_id;
        part->parts_parent = kfhd->parent_obj_id;
        part->parts_id = kfhd->kf_obj_id;
        part->init_pos[0] = pSg->obj[kfhd->kf_obj_id].pos.x;
        part->init_pos[1] = pSg->obj[kfhd->kf_obj_id].pos.y;
        part->init_pos[2] = pSg->obj[kfhd->kf_obj_id].pos.z;

        if (kfhd->pos_keys != 0) {
            int cnt = 0;

            // BUG: compares the last key with what stands behind it
            for (cnt = 0; cnt < kfhd->pos_keys; cnt++) {
                StKfPos *next = &kfa->pos[cnt + 1];    // our name

                kfPos = &kfa->pos[cnt];
                if (kfPos->vx != next->vx || kfPos->vy != next->vy || kfPos->vz != next->vz) {
                    part->start_frame = kfPos->key;
                    part->start_pos[0] = kfPos->vx;
                    part->start_pos[1] = kfPos->vy;
                    part->start_pos[2] = kfPos->vz;
                    break;
                }
            }
            kfPos = &kfa->pos[kfhd->pos_keys - 1];
            part->end_pos[0] = kfPos->vx;
            part->end_pos[1] = kfPos->vy;
            part->end_pos[2] = kfPos->vz;
        }

        part->end_qrot.x = part->start_qrot.x = part->end_qrot.y = part->start_qrot.y
            = part->end_qrot.z = part->start_qrot.z = 0.0f;
        part->end_qrot.w = part->start_qrot.w = 1.0f;
        if (kfhd->rot_keys != 0) {
            int cnt = 0;

            for (cnt = 0; cnt < kfhd->rot_keys; cnt++) {
                StKfRot *next = &kfa->rot[cnt + 1];    // our name

                kfRot = &kfa->rot[cnt];
                if (kfRot->x != next->x || kfRot->y != next->y || kfRot->z != next->z || kfRot->w != next->w) {
                    part->start_frame = kfRot->key;
                    part->start_qrot.x = kfRot->x;
                    part->start_qrot.y = kfRot->y;
                    part->start_qrot.z = kfRot->z;
                    part->start_qrot.w = kfRot->w;
                    break;
                }
            }
            kfRot = &kfa->rot[kfhd->rot_keys - 1];
            part->end_qrot.x = kfRot->x;
            part->end_qrot.y = kfRot->y;
            part->end_qrot.z = kfRot->z;
            part->end_qrot.w = kfRot->w;

            if (part->end_qrot.x == 1.0f || part->end_qrot.x == -1.0f) {
                loopCheck |= 1;
            }
            if (part->end_qrot.y == 1.0f || part->end_qrot.y == -1.0f) {
                loopCheck |= 2;
            }
            if (part->end_qrot.z == 1.0f || part->end_qrot.z == -1.0f) {
                loopCheck |= 4;
            }

            {
                float ftemp;

                if (part->end_qrot.x > 0.0f) {
                    ftemp = 1.0f - part->end_qrot.x;
                } else {
                    ftemp = -1.0f - part->end_qrot.x;
                }
                if (!(loopCheck & 1)) {
                    if (ftemp < 0.012f && ftemp > -0.012f) {
                        loopCheck |= 1;
                    }
                }
                if (part->end_qrot.y >= 0.0f) {
                    ftemp = 1.0f - part->end_qrot.y;
                } else {
                    ftemp = -1.0f - part->end_qrot.y;
                }
                if (!(loopCheck & 2)) {
                    if (ftemp < 0.012f && ftemp > -0.012f) {
                        loopCheck |= 2;
                    }
                }
                if (part->end_qrot.z > 0.0f) {
                    ftemp = 1.0f - part->end_qrot.z;
                } else {
                    ftemp = -1.0f - part->end_qrot.z;
                }
                if (!(loopCheck & 4)) {
                    if (ftemp < 0.012f && ftemp > -0.012f) {
                        loopCheck |= 4;
                    }
                }
            }
            if (loopCheck & 7) {
                part->loop = 1;
            }
        }
        partsCount++;
    }
    return partsCount;
}

/*
================
PrintMotionParts

Does nothing. Nothing in the game calls it.
================
*/
void PrintMotionParts(StMotionParts *motParts)
{
}

/*
================
_get_OyaJoint

Where the point `pos` lies as seen from part `id` of a model. Nothing in the game calls it.
================
*/
StVector4 _get_OyaJoint(StSG *sg, int id, StVector4 *pos)
{
    StObj3D *obj = &sg->obj[id];
    sceVu0FMATRIX mat;
    sceVu0FMATRIX imat;
    StVector4 pos_ans;

    *(StMatrix *) mat = qtToMatrix(obj->qrot);
    mat[3][0] = obj->pos.x;
    mat[3][1] = obj->pos.y;
    mat[3][2] = obj->pos.z;
    sceVu0InversMatrix(imat, mat);
    sceVu0ApplyMatrix(&pos_ans.x, imat, &pos->x);
    return pos_ans;
}
