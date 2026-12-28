// 3lr_car.c -- the model of a car that hops: its arms, tyres, weight and steering, and what the developers had shown of them

#include "common.h"
#include "baselib/util/mathu.h"
#include "baselib/util/quaternion.h"

static void imp_dd_setPos(int id, StVector4 *pos);
static void imp_calcTire(StImpara *imp);

StObj3D dd_obj[8];
StSprite SprBound[4];
StSprite SprWeight[4];
StSprite SprArm[4];
StSprite SprDamper[4];
StSprite SprREHIT;

/*
================
get_OyaJoint

A position as object id of the scene sees it, without its scale
================
*/
StVector4 get_OyaJoint(StSG *sg, int id, StVector4 *pos)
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

/*
================
obj3d_inversMat

Builds the inverse of pObj's local transform matrix from its rotation, scale, and position and writes it to mat
================
*/
void obj3d_inversMat(StObj3D *pObj, float (*mat)[4])
{
    *(StMatrix *) mat = qtToMatrix(pObj->qrot);
    sceVu0ScaleVector(mat[0], mat[0], pObj->scale.x);
    sceVu0ScaleVector(mat[1], mat[1], pObj->scale.y);
    sceVu0ScaleVector(mat[2], mat[2], pObj->scale.z);
    mat[3][0] = pObj->pos.x;
    mat[3][1] = pObj->pos.y;
    mat[3][2] = pObj->pos.z;
    sceVu0InversMatrix(mat, mat);
}

/*
================
Imp_getCenter4W

The point in the middle of the four tyres
================
*/
StVector4 Imp_getCenter4W(StImpara *imp)
{
    StVector4 pos;
    StVector4 quater = { 0.25f, 0.25f, 0.25f, 0.25f };

    // BUG: tyres 1 to 3 lack their `.pos`; the call adds up the first four words of each StTire
    sceVu0AddVector(&pos.x, &imp->tire[0].pos.x, (float *) &imp->tire[1]);
    sceVu0AddVector(&pos.x, &pos.x, (float *) &imp->tire[2]);
    sceVu0AddVector(&pos.x, &pos.x, (float *) &imp->tire[3]);
    sceVu0MulVector(&pos.x, &pos.x, &quater.x);

    return pos;
}

/*
================
imp_weightViewer

Draws debug bar sprites for each wheel's load ratio, damper level, suspension bottoming, and rebound
================
*/
void imp_weightViewer(StImpara *imp)
{
    int ii;
    int hsize;

    for (ii = 0; ii < 4; ii++) {
        hsize = -(int) (imp->tire[ii].weight_per * 80.0f) - 2;
        Sprite_initEz(&SprWeight[ii], -1, -1, 2);
        if (imp->tire[ii].touch) {
            Sprite_setRGBA(&SprWeight[ii], 160, 160, 16, 64);
        } else if (imp->tire[ii].hit) {
            Sprite_setRGBA(&SprWeight[ii], 160, 16, 16, 64);
        } else {
            Sprite_setRGBA(&SprWeight[ii], 16, 128, 16, 64);
        }
        Sprite_setRect(&SprWeight[ii], (ii & 1) * 16 + 210, ((ii & 2) >> 1) * 90 - 20, 8, hsize);
        Sprite_setZ(&SprWeight[ii], 30000000);
        Sprite_entry(&SprWeight[ii]);
    }

    for (ii = 0; ii < 4; ii++) {
        hsize = (int) (imp->tire[ii].tire_damper / imp->tire[ii].tire_damper_max * 80.0f) - 2;
        Sprite_initEz(&SprDamper[ii], -1, -1, 2);
        Sprite_setRGBA(&SprDamper[ii], 32, 32, 128, 64);
        Sprite_setRect(&SprDamper[ii], (ii & 1) * 16 + 220, ((ii & 2) >> 1) * 90 - 20, 8, hsize);
        Sprite_setZ(&SprDamper[ii], 30000000);
        Sprite_entry(&SprDamper[ii]);
    }

    for (ii = 0; ii < 4; ii++) {
        Sprite_initEz(&SprArm[ii], -1, -1, 2);
        if (imp->arm[ii].sus_bottom) {
            Sprite_setRGBA(&SprArm[ii], 160, 16, 16, 64);
        } else {
            Sprite_setRGBA(&SprArm[ii], 16, 64, 16, 64);
        }
        Sprite_setRect(&SprArm[ii], (ii & 1) * 16 + 210, ((ii & 2) >> 1) * 90 - 19, 8, 4);
        Sprite_setZ(&SprArm[ii], 30000000);
        Sprite_entry(&SprArm[ii]);
    }

    for (ii = 0; ii < 4; ii++) {
        Sprite_initEz(&SprBound[ii], -1, -1, 2);
        Sprite_setRGBA(&SprBound[ii], 16, 16, 127, 64);
        Sprite_setRect(&SprBound[ii], (ii & 1) * 16 + 202, ((ii & 2) >> 1) * 94 - 20, 8, -imp->tire[ii].rebound * 4.0f);
        Sprite_setZ(&SprBound[ii], 30000000);
        Sprite_entry(&SprBound[ii]);
    }
}

/*
================
Tire_init

Initialises a tyre's state and default damper parameters from its 3D object
================
*/
void Tire_init(StTire *tire, StObj3D *tire_obj)
{
    tire->obj = tire_obj;
    tire->tire_size = tire->obj->clip_max_r;
    tire->speed = *(StVector4 *) fvZero;
    tire->pos = *(StVector4 *) fvZero;
    tire->pos_old = *(StVector4 *) fvZero;
    tire->tire_pow = *(StVector4 *) fvZero;
    tire->hit_moment = qtBase;
    tire->touch = 0;
    tire->rebound = 0.0f;
    tire->hit = 0;
    tire->hit_old = 0;
    tire->weight_per = 0.25f;
    tire->weight_old = 0.0f;
    tire->ground_y = -29.1f;
    tire->tire_damper = 0.0f;
    tire->tire_damper_max = 1469.9998f;
    tire->tire_damper_spoile = 0.9f;
}

/*
================
CPoint_init

Initialises a collision point's state from its 3D object and collision radius
================
*/
void CPoint_init(StCPoint *cpnt, StObj3D *obj, float size)
{
    cpnt->pos = *(StVector4 *) fvZero;
    cpnt->pos_old = *(StVector4 *) fvZero;
    cpnt->pow = *(StVector4 *) fvZero;
    cpnt->hit_moment = qtBase;
    cpnt->obj = obj;
    cpnt->obj_size = size;
    cpnt->hit = 0;
    cpnt->hit_old = 0;
}

/*
================
CPoint_HitCheck

Updates a collision point's world position from its 3D object
================
*/
void CPoint_HitCheck(StCPoint *cpnt)
{
    cpnt->pos = Obj3D_getWorldPos(cpnt->obj);
}

/*
================
Arm_setSlide

Moves an arm that slides along its axis, as far as it is drawn out
================
*/
void Arm_setSlide(StArm *arm)
{
    if (arm->flag & 0x10) {
        arm->arm_slide.x = arm->arm_slide_org.x + arm->arm_len;
        arm->ppt_obj->pos.x = arm->arm_slide.x;
        return;
    }
    if (arm->flag & 0x20) {
        arm->arm_slide.y = arm->arm_slide_org.y + arm->arm_len;
        arm->ppt_obj->pos.y = arm->arm_slide.y;
        return;
    }
    if ((arm->flag & 0x40) == 0) {
        return;
    }
    arm->arm_slide.z = arm->arm_slide_org.z + arm->arm_len;
    arm->ppt_obj->pos.z = arm->arm_slide.z;
}

/*
================
Arm_init

Initialises a suspension arm's objects, rotation limits, and hop parameters, and stores its base slide position when a slide axis flag is set
================
*/
void Arm_init(StArm *arm, StObj3D *arm_obj, StObj3D *ppt_obj, float rmin, float rmax, int flag)
{
    arm->flag = flag;
    arm->arm_obj = arm_obj;
    arm->ppt_obj = ppt_obj;
    arm->rot_min = rmin;
    arm->rot_max = rmax;
    arm->arm_len_max = 30.0f;
    arm->arm_len = 0.0f;
    arm->rspd = 0.0f;
    arm->rot = (rmin + rmax) * 0.5f;
    arm->revers_damper = 0.0f;
    arm->pad_timer = 0;
    arm->hop_mask = 0;
    arm->hop_pow_max = 4;
    arm->hop_pow = 0;
    arm->is_hop = 0;
    arm->sus_bottom = 1;
    if (flag & 0x70) {
        arm->arm_size = arm_obj->clip_max_r;
        arm->arm_slide.x = arm->arm_slide_org.x = ppt_obj->pos.x;
        arm->arm_slide.y = arm->arm_slide_org.y = ppt_obj->pos.y;
        arm->arm_slide.z = arm->arm_slide_org.z = ppt_obj->pos.z;
        Arm_setSlide(arm);
    }
}

/*
================
Arm_setSusMax

Sets the minimum and maximum rotation angles for a suspension arm
================
*/
void Arm_setSusMax(StArm *arm, float rmin, float rmax)
{
    arm->rot_min = rmin;
    arm->rot_max = rmax;
}

/*
================
Arm_rearArmCtrl

Limits the rotation difference between the two rear suspension arms to 15 degrees by clamping the larger angle
================
*/
void Arm_rearArmCtrl(StImpara *imp)
{
    StArm *arm2 = &imp->arm[2];
    StArm *arm3 = &imp->arm[3];
    float rot_sub = arm2->rot - arm3->rot;

    if (fabsf(rot_sub) > PI / 12.0f) {
        if (arm2->rot < arm3->rot) {
            arm3->rot = arm2->rot + PI / 12.0f;
        } else {
            arm2->rot = arm3->rot + PI / 12.0f;
        }
    }
}

static StVector4 bank = { 0.0f };

/*
================
Arm_op

Updates one suspension arm from player pad input, advancing its rotation, object orientation, bottoming flag, hop trigger, and slide extension
================
*/
void Arm_op(StImpara *imp, int arm_id, int arm_key, float arm_rot_add, float hop_power, int player)
{
    StArm *arm = &imp->arm[arm_id];
    StTire *tire = &imp->tire[arm_id];
    StVector4 euler;
    int PAD;
    int TRG;
    float rr;

    if (player != 0) {
        PAD = pad2;
        TRG = trg2;
    } else {
        PAD = pad1;
        TRG = trg1;
    }

    if (arm_key & TRG) {
        rr = arm_rot_add;
    } else if (arm_key & PAD) {
        rr = arm_rot_add * 0.01f;
    } else if (tire->touch) {
        if (arm_id < 2) {
            rr = -arm_rot_add * 0.0075;
        } else {
            rr = -arm_rot_add * 0.008;
        }
    } else if (arm_id < 2) {
        rr = 0.0f;
    } else {
        rr = -arm_rot_add * 0.005f;
    }

    if (arm->revers_damper * rr < 0.0f) {
        arm->rspd *= 0.1f;
    }
    arm->rspd += rr;
    arm->revers_damper = rr;

    arm->rot += arm->rspd;
    if (arm->rot < arm->rot_min) {
        arm->rspd *= -0.2f;
        arm->rot = arm->rot_min;
    } else if (arm->rot > arm->rot_max) {
        arm->rspd *= -0.2f;
        arm->rot = arm->rot_max;
    }

    euler.x = euler.y = euler.z = 0.0f;
    if (arm->flag & 0x1) {
        euler.x = arm->rot;
    } else {
        euler.z = arm->rot;
    }
    arm->arm_obj->qrot = qtFromEuler(euler);
    if (arm->flag & 0x4) {
        bank.z = -arm->rot;
        arm->ppt_obj->qrot = qtFromEuler(bank);
    }

    if (tire->touch && fabsf(arm->rspd) < 0.0005f) {
        arm->sus_bottom = 1;
    } else {
        arm->sus_bottom = 0;
    }

    if (arm->pad_timer > 0) {
        arm->pad_timer--;
    }
    if (arm->hop_mask > 0) {
        arm->hop_mask--;
    } else if ((arm_key & TRG) && tire->touch) {
        arm->hop_pow = hop_power;
        arm->hop_mask = 21;
        arm->is_hop = 1;
        arm->pad_timer = 2;
    }

    arm->arm_len = arm->arm_len_max * (arm->rot / arm->rot_min);
    Arm_setSlide(arm);
}

/*
================
Arm_op_RotAdd

Advances one suspension arm by a direct angular increment while pulling it back inside its limits, and updates its orientation and slide
================
*/
void Arm_op_RotAdd(StImpara *imp, int arm_id, float add_val, float arm_rot_add)
{
    StArm *arm = &imp->arm[arm_id];
    StTire *tire = &imp->tire[arm_id];
    StVector4 euler;
    float rr = 0.0f;

    if (add_val != 0.0) {
        rr = add_val;
    }
    if (arm->rot_max < arm->rot) {
        if (arm_id < 2) {
            rr -= arm_rot_add * 0.0075;
        } else {
            rr -= arm_rot_add * 0.008;
        }
    } else if (arm->rot < arm->rot_min) {
        if (arm_id < 2) {
            rr += arm_rot_add * 0.0075;
        } else {
            rr += arm_rot_add * 0.008;
        }
    }

    arm->rspd += rr;
    arm->revers_damper = rr;

    arm->rot += arm->rspd;
    if (arm->rot < arm->rot_min) {
        arm->rspd *= -0.2f;
        arm->rot = arm->rot_min;
    } else if (arm->rot > arm->rot_max) {
        arm->rspd *= -0.2f;
        arm->rot = arm->rot_max;
    }

    euler.x = euler.y = euler.z = 0.0f;
    if (arm->flag & 0x1) {
        euler.x = arm->rot;
    } else {
        euler.z = arm->rot;
    }
    arm->arm_obj->qrot = qtFromEuler(euler);
    if (arm->flag & 0x4) {
        bank.z = -arm->rot;
        arm->ppt_obj->qrot = qtFromEuler(bank);
    }

    if (tire->touch && fabsf(arm->rspd) < 0.0005f) {
        arm->sus_bottom = 1;
    } else {
        arm->sus_bottom = 0;
    }

    arm->arm_len = arm->arm_len_max * (arm->rot / arm->rot_min);
    Arm_setSlide(arm);
}

/*
================
imp_ctrl_obj_init

Fills tbl with pointers to the scene's 20 car-part objects by their object type, printing a message for any missing type
================
*/
void imp_ctrl_obj_init(StSG *sg, StObj3D **tbl)
{
    int ii;
    int obj;
    StScn *scn = sg->tScnf.data;

    for (ii = 0; ii < 20; ii++) {
        for (obj = 0; obj < sg->num_obj; obj++) {
            if (scn[obj].object_type == ii) {
                tbl[ii] = &sg->obj[obj];
                break;
            }
        }
        if (obj == sg->num_obj) {
            printf("\n !!!!!!!!!! no  object_type %d\n", ii);
        }
    }
}

/*
================
imp_init

Finds the objects of the car's scene that this file moves
================
*/
void imp_init(StImpara *imp, StSG *sg)
{
    imp_ctrl_obj_init(sg, imp->ctrl_obj);
}

/*
================
imp_setTireGroundPos

Sets each tyre's ground height from a wave function of its horizontal position
================
*/
void imp_setTireGroundPos(StImpara *imp)
{
    int ii;
    float ang;    // our name

    for (ii = 0; ii < 4; ii++) {
        ang = fmodf((imp->tire[ii].pos.x * 2.0f + imp->tire[ii].pos.z) * 0.001f, PI * 2.0f);
        imp->tire[ii].ground_y = -fabsf(sinf(ang) * 100.0f);
    }
}

/*
================
imp_setRY

Rotates the car root object to yaw angle ry around the Y axis
================
*/
void imp_setRY(StImpara *imp, float ry)
{
    StVector4 euler;

    memset(&euler, 0, sizeof(StVector4));
    euler.y = ry;
    imp->ctrl_obj[OT_root]->qrot = qtFromEuler(euler);
}

/*
================
imp_setPos

Moves the car root object to position (xx, yy, zz)
================
*/
void imp_setPos(StImpara *imp, float xx, float yy, float zz)
{
    imp->ctrl_obj[OT_root]->pos.x = xx;
    imp->ctrl_obj[OT_root]->pos.y = yy;
    imp->ctrl_obj[OT_root]->pos.z = zz;
}

/*
================
imp_posture_FSusMax

Sets how far the two front arms can turn, the same for both sides
================
*/
void imp_posture_FSusMax(StImpara *imp, float val)
{
    StArm *arm = imp->arm;    // our name

    Arm_setSusMax(&arm[0], 0.0f, val);
    Arm_setSusMax(&arm[1], -val, 0.0f);
}

/*
================
imp_posture_RSusMax

Sets how far the two rear arms can turn: from -max to min
================
*/
void imp_posture_RSusMax(StImpara *imp, float min, float max)
{
    StArm *arm = imp->arm;    // our name

    Arm_setSusMax(&arm[2], -max, min);
    Arm_setSusMax(&arm[3], -max, min);
}

/*
================
imp_posture_init

Resets the car scene and initialises the tyres, suspension arms, steering, weight bias vectors, and starting tyre positions
================
*/
void imp_posture_init(StImpara *imp, StSG *sg)
{
    StArm *arm = imp->arm;
    StTire *tire = imp->tire;
    int ii;

    SG_reset(sg);
    imp_init(imp, sg);

    imp->sg = sg;
    imp->weight = 1680.0f;
    imp->weight_org = 1680.0f;

    Tire_init(&tire[0], imp->ctrl_obj[OT_tire_fl]);
    Tire_init(&tire[1], imp->ctrl_obj[OT_tire_fr]);
    Tire_init(&tire[2], imp->ctrl_obj[OT_tire_rl]);
    Tire_init(&tire[3], imp->ctrl_obj[OT_tire_rr]);

    imp->num_cpoint = 1;

    Arm_init(&arm[0], imp->ctrl_obj[OT_Lowerarm_L], imp->ctrl_obj[OT_Upright_L], 0.0f, PI / 6.0f, 0x6);
    Arm_init(&arm[1], imp->ctrl_obj[OT_Lowerarm_R], imp->ctrl_obj[OT_Upright_R], -PI / 6.0f, 0.0f, 0x6);
    Arm_init(&arm[2], imp->ctrl_obj[OT_tarm_l1], imp->ctrl_obj[OT_tarm_l2], -PI / 3.0f, 0.1f, 0x41);
    Arm_init(&arm[3], imp->ctrl_obj[OT_tarm_r1], imp->ctrl_obj[OT_tarm_r2], -PI / 3.0f, 0.1f, 0x41);

    imp->accel = 0.0f;
    imp->hop_mode = 0;
    imp->mov_spd = *(StVector4 *) fvZero;
    imp->rot_spd = qtBase;
    imp->steer = 0.0f;
    imp->steer_spd = 0.0f;
    imp->steer_look = 0.0f;
    imp_steerMove(imp);

    imp->ctrl_obj[OT_root]->qrot = qtBase;
    imp_setPos(imp, 0.0f, 0.0f, 0.0f);
    imp->ctrl_obj[OT_root]->pos.x = 0.0f;
    imp->ctrl_obj[OT_root]->pos.y = 0.0f;
    imp->ctrl_obj[OT_root]->pos.z = 0.0f;

    {
        StVector4 pos[2];    // our name

        pos[0] = Obj3D_getWorldPos(imp->ctrl_obj[OT_tire_fl]);
        pos[1] = Obj3D_getWorldPos(imp->ctrl_obj[OT_tire_rl]);

        sceVu0InterVector(&imp->center_bias.x, &pos[0].x, &pos[1].x, 0.51f);
        imp->center_bias.x = 0.0f;

        sceVu0InterVector(&imp->front_bias.x, &pos[0].x, &pos[1].x, 0.6f);
        imp->front_bias.x = 0.0f;

        sceVu0InterVector(&imp->rear_bias.x, &pos[0].x, &pos[1].x, 0.41f);
        imp->rear_bias.x = 0.0f;

        printf("imp center %f,%f,%f\n", imp->center_bias.x, imp->center_bias.y, imp->center_bias.z);
        printf("imp front  %f,%f,%f\n", imp->front_bias.x, imp->front_bias.y, imp->front_bias.z);
        printf("imp rear   %f,%f,%f\n", imp->rear_bias.x, imp->rear_bias.y, imp->rear_bias.z);
    }

    imp_calcTire(imp);
    for (ii = 0; ii < 4; ii++) {
        tire[ii].pos_old = tire[ii].pos;
    }
}

/*
================
turn2obj

Orients obj from pos1 toward pos2, converting the rotation into its parent object's local space when it has a parent
================
*/
void turn2obj(StObj3D *obj, StVector4 pos1, StVector4 pos2)
{
    StVector4 def_ang;
    StMatrix ko_localworld;
    StMatrix inv;
    StMatrix ans;
    float ylen;

    ylen = pos2.y - pos1.y;
    pos2.y = 0.0f;
    pos1.y = 0.0f;

    def_ang.x = atan2f(vecDistance(&pos2, &pos1), ylen);
    def_ang.y = atan2f(pos2.x - pos1.x, pos2.z - pos1.z);
    def_ang.z = 0.0f;

    sceVu0UnitMatrix((sceVu0FVECTOR *) &ko_localworld);
    sceVu0RotMatrixX((sceVu0FVECTOR *) &ko_localworld, (sceVu0FVECTOR *) &ko_localworld, def_ang.x);
    sceVu0RotMatrixY((sceVu0FVECTOR *) &ko_localworld, (sceVu0FVECTOR *) &ko_localworld, def_ang.y);
    sceVu0RotMatrixZ((sceVu0FVECTOR *) &ko_localworld, (sceVu0FVECTOR *) &ko_localworld, def_ang.z);

    if (obj->oya_obj) {
        sceVu0FMATRIX oya_mat;        // our name
        float (*dst)[4] = oya_mat;    // our name

        memcpy(dst, Obj3D_getLocalWorldMatrix(obj->oya_obj), sizeof(sceVu0FMATRIX));
        sceVu0Normalize(oya_mat[0], oya_mat[0]);
        sceVu0Normalize(oya_mat[1], oya_mat[1]);
        sceVu0Normalize(oya_mat[2], oya_mat[2]);

        sceVu0InversMatrix((sceVu0FVECTOR *) &inv, oya_mat);
        sceVu0MulMatrix((sceVu0FVECTOR *) &ans, (sceVu0FVECTOR *) &inv, (sceVu0FVECTOR *) &ko_localworld);
        obj->qrot = qtFromMatrix(ans);
    } else {
        obj->qrot = qtFromMatrix(ko_localworld);
    }
    obj->qrot = qtNormalize(obj->qrot);
}

/*
================
imp_setDef

Positions and orients the rear differential between the rear dampers toward the engine, aims the rear dampers and springs, and scales them to fit
================
*/
void imp_setDef(StImpara *imp)
{
    StVector4 vec1;
    StVector4 pos[5];
    StMatrix mat;
    StMatrix yr_mat;
    StVector4 *xd;
    StVector4 *yd;
    StVector4 *zd;
    float len;    // our name

    xd = (StVector4 *) &mat.m00;
    yd = (StVector4 *) &mat.m04;
    zd = (StVector4 *) &mat.m08;

    pos[0] = Obj3D_getWorldPos(imp->ctrl_obj[OT_damper_rl]);
    pos[1] = Obj3D_getWorldPos(imp->ctrl_obj[OT_damper_rr]);
    pos[2] = Obj3D_getWorldPos(imp->ctrl_obj[OT_bane_rl]);
    pos[3] = Obj3D_getWorldPos(imp->ctrl_obj[OT_bane_rr]);
    pos[4] = Obj3D_getWorldPos(imp->ctrl_obj[OT_engine]);

    sceVu0InterVector(&vec1.x, &pos[0].x, &pos[1].x, 0.5f);
    imp->ctrl_obj[OT_deff]->pos.x = vec1.x;
    imp->ctrl_obj[OT_deff]->pos.y = vec1.y;
    imp->ctrl_obj[OT_deff]->pos.z = vec1.z;

    sceVu0SubVector(&xd->x, &pos[4].x, &imp->ctrl_obj[OT_deff]->pos.x);
    sceVu0Normalize(&xd->x, &xd->x);

    sceVu0SubVector(&zd->x, &pos[1].x, &pos[0].x);
    sceVu0Normalize(&zd->x, &zd->x);

    sceVu0OuterProduct(&yd->x, &zd->x, &xd->x);
    sceVu0Normalize(&yd->x, &yd->x);

    sceVu0UnitMatrix((sceVu0FVECTOR *) &yr_mat);
    sceVu0RotMatrixY((sceVu0FVECTOR *) &yr_mat, (sceVu0FVECTOR *) &yr_mat, -PI / 2.0f);

    sceVu0MulMatrix((sceVu0FVECTOR *) &mat, (sceVu0FVECTOR *) &mat, (sceVu0FVECTOR *) &yr_mat);

    imp->ctrl_obj[OT_deff]->qrot = qtFromMatrix(mat);
    imp->ctrl_obj[OT_deff]->qrot = qtNormalize(imp->ctrl_obj[OT_deff]->qrot);

    turn2obj(imp->ctrl_obj[OT_damper_rl], pos[2], pos[0]);
    turn2obj(imp->ctrl_obj[OT_bane_rl], pos[2], pos[0]);
    turn2obj(imp->ctrl_obj[OT_damper_rr], pos[3], pos[1]);
    turn2obj(imp->ctrl_obj[OT_bane_rr], pos[3], pos[1]);

    len = vecDistance(&pos[0], &pos[2]);
    imp->ctrl_obj[OT_damper_rl]->scale.y = len * (1.0f / 30.0f);
    imp->ctrl_obj[OT_bane_rl]->scale.y = len * (1.0f / 38.0f);

    len = vecDistance(&pos[1], &pos[3]);
    imp->ctrl_obj[OT_damper_rr]->scale.y = len * (1.0f / 30.0f);
    imp->ctrl_obj[OT_bane_rr]->scale.y = len * (1.0f / 38.0f);

    pos[0] = Obj3D_getWorldPos(imp->ctrl_obj[OT_damper_rl]);
    pos[1] = Obj3D_getWorldPos(imp->ctrl_obj[OT_damper_rr]);
    pos[2] = Obj3D_getWorldPos(imp->ctrl_obj[OT_bane_rl]);
    pos[3] = Obj3D_getWorldPos(imp->ctrl_obj[OT_bane_rr]);
}

/*
================
imp_posture_pad

Updates all four suspension arms from player pad input and limits the angle difference between the two rear arms
================
*/
void imp_posture_pad(StImpara *imp, int player)
{
    Arm_op(imp, 0, SCE_PADL1 | SCE_PADRup | SCE_PADRleft | 0x400, PI / 40.0f, -1.361111f, player);
    Arm_op(imp, 1, SCE_PADR1 | SCE_PADRup | SCE_PADRright | 0x400, -PI / 40.0f, -1.361111f, player);
    Arm_op(imp, 2, SCE_PADL2 | SCE_PADRdown | SCE_PADRleft | 0x400, -PI / 120.0f, 0.0f, player);
    Arm_op(imp, 3, SCE_PADR2 | SCE_PADRdown | SCE_PADRright | 0x400, -PI / 120.0f, 0.0f, player);
    Arm_rearArmCtrl(imp);
}

/*
================
imp_posture_fhop

Drives the front suspension arms from triangle button input for front-hopping, tilts the rear arms at a fixed rate, and limits rear-arm skew
================
*/
void imp_posture_fhop(StImpara *imp, int player)
{
    Arm_op(imp, 0, SCE_PADRup, PI / 40.0f, -1.361111f, player);
    Arm_op(imp, 1, SCE_PADRup, -PI / 40.0f, -1.361111f, player);
    Arm_op_RotAdd(imp, 2, -PI / 800.0f, -PI / 800.0f);
    Arm_op_RotAdd(imp, 3, -PI / 800.0f, -PI / 800.0f);
    Arm_rearArmCtrl(imp);
}

/*
================
imp_posture_intro

Steps all four suspension arms at fixed rates during the intro sequence and limits rear-arm skew.
The player parameter is unused.
================
*/
void imp_posture_intro(StImpara *imp, int player)
{
    Arm_op_RotAdd(imp, 0, 0.0f, PI / 400.0f);
    Arm_op_RotAdd(imp, 1, 0.0f, -PI / 400.0f);
    Arm_op_RotAdd(imp, 2, -PI / 800.0f, -PI / 800.0f);
    Arm_op_RotAdd(imp, 3, -PI / 800.0f, -PI / 800.0f);
    Arm_rearArmCtrl(imp);
}

/*
================
imp_set_Tire_touch

Updates each tyre's ground touch and hit flags from its vertical position and radius, and sums the car's touch, hit, and active-hit counts
================
*/
void imp_set_Tire_touch(StImpara *imp)
{
    StTire *tire = imp->tire;
    int ii;

    imp->hit_av = 0;
    imp->touch = 0;
    imp->hit = 0;
    for (ii = 0; ii < 4; ii++, tire++) {
        if (tire->pos.y > -3.1f - tire->tire_size) {
            tire->touch = 1;
        } else {
            tire->touch = 0;
        }
        if (tire->pos.y > 0.5f - tire->tire_size) {
            tire->hit = 1;
        } else {
            tire->hit = 0;
        }
        imp->touch += tire->touch;
        imp->hit += tire->hit;
        imp->hit_av += tire->hit | tire->hit_old;
    }
}

/*
================
imp_set_Tire_low

Sorts the numbers of the tyres in imp->low by height, the lowest one first. Only that one is certain to be right.
================
*/
void imp_set_Tire_low(StImpara *imp)
{
    int *low = imp->low;
    StTire *tire = imp->tire;

    if (tire[0].pos.y > tire[1].pos.y) {
        low[0] = 0;
        low[3] = 1;
    } else {
        low[0] = 1;
        low[3] = 0;
    }

    if (tire[2].pos.y > tire[3].pos.y) {
        low[1] = 2;
        low[2] = 3;
    } else {
        low[1] = 3;
        low[2] = 2;
    }

    if (tire[low[2]].pos.y < tire[low[3]].pos.y) {
        low[2] = low[3];    // BUG: low[3] keeps its tyre, so that one stands in the list twice and another is missing
    }

    if (tire[low[0]].pos.y < tire[low[1]].pos.y) {
        int tmp = low[1];    // our name

        low[1] = low[0];
        low[0] = tmp;
    }
}

/*
================
imp_calcTire

Updates each tyre's world position from its 3D object
================
*/
static void imp_calcTire(StImpara *imp)
{
    StTire *tire = imp->tire;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        tire->pos = Obj3D_getWorldPos(tire->obj);
        tire++;
    }
}

/*
================
imp_setTireMoment

Finds the car's centre of weight for its way of hopping and the turn that each tyre's push gives the car around it
================
*/
void imp_setTireMoment(StImpara *imp)
{
    int ii;
    StTire *tire;    // our name
    StVector4 new_pos;
    StVector4 sub1;
    StVector4 *center_base = &imp->center_bias;

    sceVu0InterVector(&imp->weight_bias.x, &center_base[imp->hop_mode].x, &imp->weight_bias.x, 0.05f);

    Obj3D_makeLWM(imp->ctrl_obj[OT_root]);
    sceVu0ApplyMatrix(&imp->hop_center.x, Obj3D_getLocalWorldMatrix(imp->ctrl_obj[OT_root]), &imp->weight_bias.x);
    imp->hop_center.x += imp->ctrl_obj[OT_root]->pos.x;
    imp->hop_center.y += imp->ctrl_obj[OT_root]->pos.y;
    imp->hop_center.z += imp->ctrl_obj[OT_root]->pos.z;

    for (ii = 0; ii < 4; ii++) {
        tire = &imp->tire[ii];
        if (imp->arm[ii].is_hop) {
            imp->arm[ii].is_hop--;
        }

        if (tire->tire_pow.y == 0.0f) {
            tire->hit_moment = qtBase;
        } else {
            sceVu0SubVector(&sub1.x, &tire->pos.x, &imp->hop_center.x);
            sceVu0Normalize(&sub1.x, &sub1.x);
            sceVu0AddVector(&new_pos.x, &tire->pos.x, &tire->tire_pow.x);
            sceVu0SubVector(&new_pos.x, &new_pos.x, &imp->hop_center.x);
            sceVu0Normalize(&new_pos.x, &new_pos.x);
            tire->hit_moment = qtFromVector(sub1, new_pos);
            sub1 = qtToEuler(tire->hit_moment);    // nothing reads the result
            tire->hit_moment = qtSlerp(tire->hit_moment, qtBase, 0.99940002f);
        }
    }
}

/*
================
limit_damper

Returns 0 for an input smaller than no_value, half of one that is smaller than dampar_val, and any other as it is
================
*/
float limit_damper(float input, float dampar_val, float no_value)
{
    if (input > 0.0f) {
        if (input < no_value) {
            return 0.0f;
        }
        if (input < dampar_val) {
            return input * 0.5f;
        }
    } else {
        if (input > -no_value) {
            return 0.0f;
        }
        if (input > -dampar_val) {
            return input * 0.5f;
        }
    }
    return input;
}

/*
================
imp_getRotMove

How far the car moves when it turns by qt around its centre of weight instead of its own middle. Two of the test objects show the places.
================
*/
StVector4 imp_getRotMove(StImpara *imp, StQuat qt)
{
    StMatrix mat;
    StVector4 center;
    StVector4 sub1;
    StVector4 ans;

    memset(&center, 0, sizeof(StVector4));
    center = imp->hop_center;

    sceVu0SubVector(&sub1.x, &imp->ctrl_obj[OT_root]->pos.x, &center.x);
    mat = qtToMatrix(qt);
    sceVu0ApplyMatrix(&ans.x, (sceVu0FVECTOR *) &mat, &sub1.x);

    dd_obj[6].pos.x = imp->ctrl_obj[OT_root]->pos.x - ans.x;
    dd_obj[6].pos.y = imp->ctrl_obj[OT_root]->pos.y - ans.y;
    dd_obj[6].pos.z = imp->ctrl_obj[OT_root]->pos.z - ans.z;

    sceVu0SubVector(&ans.x, &ans.x, &sub1.x);

    dd_obj[5].pos.x = imp->ctrl_obj[OT_root]->pos.x;
    dd_obj[5].pos.y = 0.0f;
    dd_obj[5].pos.z = imp->ctrl_obj[OT_root]->pos.z;
    dd_obj[5].scale.x = 1.0f;
    dd_obj[5].scale.y = 0.0f;
    dd_obj[5].scale.z = 1.0f;

    return ans;
}

/*
================
imp_std_ground_force

Lays the car on the ground: tilts it the way the ground under its tyres is tilted, puts it down there and slows its fall.
A car that rises fast enough is left alone.
================
*/
void imp_std_ground_force(StImpara *imp)
{
    StQuat rot;
    StVector4 normal1;
    StVector4 normal2;
    int ii;
    int low;

    if (imp->mov_spd.y < -0.5444444f) {
        return;
    }

    imp_calcTire(imp);
    imp_set_Tire_touch(imp);
    if (imp->hit != 0) {
        if (imp->tire[2].pos.y > imp->tire[3].pos.y) {
            low = 2;
        } else {
            low = 3;
        }
        PolyNormal(&normal1, &imp->tire[0].pos, &imp->tire[1].pos, &imp->tire[low].pos);
        sceVu0Normalize(&normal1.x, &normal1.x);

        for (ii = 0; ii < 4; ii++) {
            if (imp->tire[ii].pos.y > imp->tire[ii].ground_y) {
                imp->tire[ii].pos.y -= imp->tire[ii].pos.y - imp->tire[ii].ground_y;
            }
        }

        if (imp->tire[2].pos.y > imp->tire[3].pos.y) {
            low = 2;
        } else {
            low = 3;
        }
        PolyNormal(&normal2, &imp->tire[0].pos, &imp->tire[1].pos, &imp->tire[low].pos);
        sceVu0Normalize(&normal2.x, &normal2.x);

        rot = qtFromVector(normal1, normal2);
        rot = qtNormalize(rot);
        imp->ctrl_obj[OT_root]->qrot = qtMultiply(rot, imp->ctrl_obj[OT_root]->qrot);
    }

    imp_calcTire(imp);
    imp_set_Tire_touch(imp);
    imp_set_Tire_low(imp);
    if (imp->tire[imp->low[0]].pos.y > imp->tire[imp->low[0]].ground_y) {
        imp->ctrl_obj[OT_root]->pos.y -= imp->tire[imp->low[0]].pos.y - imp->tire[imp->low[0]].ground_y;
        imp->mov_spd.y *= 0.2f;
    } else if (imp->mov_spd.y > 0.0f && imp->tire[imp->low[0]].pos.y - imp->tire[imp->low[0]].ground_y > -1.0f) {
        imp->ctrl_obj[OT_root]->pos.y -= imp->tire[imp->low[0]].pos.y - imp->tire[imp->low[0]].ground_y;
        imp->mov_spd.y *= 0.1f;
    }
    imp_set_Tire_touch(imp);
}

/*
================
imp_weight_ctrl

Moves each tyre's share of the weight slowly toward its present one.
The farther a tyre on the ground is from the centre of weight, the more it carries.
================
*/
void imp_weight_ctrl(StImpara *imp)
{
    int ii;
    float weight[4];
    float dist[4];
    float all;

    all = 0.0f;

    for (ii = 0; ii < 4; ii++) {
        if (imp->tire[ii].hit) {
            dist[ii] = vecDistance(&imp->hop_center, &imp->tire[ii].pos);
        } else {
            dist[ii] = 0.0f;
        }
        all += dist[ii];
    }

    for (ii = 0; ii < 4; ii++) {
        if (all == 0.0f) {
            weight[ii] = 0.0f;
        } else {
            weight[ii] = dist[ii] / all;
        }
    }

    for (ii = 0; ii < 4; ii++) {
        imp->tire[ii].weight_per -= (imp->tire[ii].weight_per - weight[ii]) * 0.01f;
    }
}

/*
================
imp_dd_create

Makes the eight test objects, small copies of object obj of the scene
================
*/
void imp_dd_create(StSG *sg, int obj)
{
    int ii;

    for (ii = 0; ii < 8; ii++) {
        Obj3D_init(&dd_obj[ii]);
        Obj3D_copy_create(&dd_obj[ii], &sg->obj[obj]);
        dd_obj[ii].scale.x = 0.25f;
        dd_obj[ii].scale.y = 0.25f;
        dd_obj[ii].scale.z = 0.25f;
    }

    dd_obj[0].scale.x = 0.5f;
    dd_obj[0].scale.y = 0.5f;
    dd_obj[0].scale.z = 0.5f;

    dd_obj[6].scale.x = 1.0f;
    dd_obj[6].scale.y = 0.1f;
    dd_obj[6].scale.z = 1.0f;
}

/*
================
imp_dd_setPos

Puts one of the test objects at a place. Nothing in the game calls it.
================
*/
static void imp_dd_setPos(int id, StVector4 *pos)
{
    dd_obj[id].pos = *(StVector3 *) pos;
}

/*
================
imp_dd_destroy

Gives the memory of the test objects back
================
*/
void imp_dd_destroy(void)
{
    int ii;

    for (ii = 0; ii < 8; ii++) {
        Obj3D_destroy(&dd_obj[ii]);
    }
}

/*
================
imp_ctrl_by_tirePos

One frame of the car's movement: moves the tyres, tilts the car the way they stand, lets it fall and turns it by what the tyres push
================
*/
void imp_ctrl_by_tirePos(StImpara *imp)
{
    int ii;
    int low;
    StQuat rot;
    StVector4 normal1;
    StVector4 normal2;
    StVector4 euler;
    StVector4 vec;

    imp_calcTire(imp);
    imp_set_Tire_touch(imp);
    imp_set_Tire_low(imp);
    low = imp->tire[2].pos.y > imp->tire[3].pos.y ? 2 : 3;

    PolyNormal(&normal1, &imp->tire[0].pos, &imp->tire[1].pos, &imp->tire[low].pos);
    sceVu0Normalize(&normal1.x, &normal1.x);

    for (ii = 0; ii < 4; ii++) {
        if (!imp->tire[ii].hit) {
            imp->tire[ii].speed.y += 0.2722222f;
        } else if (imp->tire[ii].speed.y > 0.0f) {
            imp->tire[ii].speed.y = 0.0f;
        }
        sceVu0AddVector(&imp->tire[ii].pos.x, &imp->tire[ii].pos.x, &imp->tire[ii].speed.x);

        if (imp->tire[ii].pos.y > imp->tire[ii].ground_y - 3.0f && imp->arm[ii].rspd != 0.0f
                && imp->tire[ii].speed.y >= 0.0f) {
            imp->tire[ii].pos.y = imp->tire[ii].ground_y;
            imp->tire[ii].speed.y = 0.0f;
        }

        if (imp->arm[ii].pad_timer != 0) {
            imp->tire[ii].rebound += imp->tire[ii].speed.y * 0.5f;
            imp->tire[ii].speed.y += imp->arm[ii].hop_pow + imp->tire[ii].rebound;
        }

        if (imp->tire[ii].pos.y > imp->tire[ii].ground_y) {
            imp->tire[ii].speed.x = imp->tire[ii].speed.z = 0.0f;
            imp->tire[ii].pos.y = imp->tire[ii].ground_y;
        }

        sceVu0AddVector(&dd_obj[ii].pos.x, &imp->tire[ii].pos.x, &imp->tire[ii].speed.x);
    }

    PolyNormal(&normal2, &imp->tire[0].pos, &imp->tire[1].pos, &imp->tire[low].pos);
    sceVu0Normalize(&normal2.x, &normal2.x);

    rot = qtFromVector(normal1, normal2);
    rot = qtNormalize(rot);
    imp->ctrl_obj[OT_root]->qrot = qtMultiply(rot, imp->ctrl_obj[OT_root]->qrot);
    imp_set_Tire_touch(imp);

    imp->mov_spd.y += 0.5444444f;
    sceVu0AddVector(&imp->ctrl_obj[OT_root]->pos.x, &imp->ctrl_obj[OT_root]->pos.x, &imp->mov_spd.x);

    imp_setTireMoment(imp);
    for (ii = 0; ii < 4; ii++) {
        imp->rot_spd = qtMultiply(imp->rot_spd, imp->tire[ii].hit_moment);
    }
    imp->rot_spd = qtNormalize(imp->rot_spd);
    imp->ctrl_obj[OT_root]->qrot = qtMultiply(imp->rot_spd, imp->ctrl_obj[OT_root]->qrot);
    imp->ctrl_obj[OT_root]->qrot = qtNormalize(imp->ctrl_obj[OT_root]->qrot);

    imp_calcTire(imp);
    imp_set_Tire_touch(imp);
    if (imp->hit != 0) {
        vec = imp_getRotMove(imp, imp->rot_spd);
        imp->ctrl_obj[OT_root]->pos.x += vec.x;
        imp->ctrl_obj[OT_root]->pos.y += vec.y;
        imp->ctrl_obj[OT_root]->pos.z += vec.z;
    }

    if (imp->hit_av >= 3) {
        imp->rot_spd = qtSlerp(imp->rot_spd, qtBase, 0.9f);
        euler = qtToEuler(imp->rot_spd);
        euler.x = limit_damper(euler.x, PI / 360.0f, PI / 360.0f / 10.0f);
        euler.y = limit_damper(euler.y, PI / 360.0f, PI / 360.0f / 10.0f);
        euler.z = limit_damper(euler.z, PI / 360.0f, PI / 360.0f / 10.0f);
        imp->rot_spd = qtFromEuler(euler);
    } else {
        imp->rot_spd = qtSlerp(imp->rot_spd, qtBase, imp->hit_av * 0.05f + 0.0005f);
    }

    for (ii = 0; ii < 4; ii++) {
        if (imp->arm[ii].sus_bottom) {
            imp->tire[ii].rebound *= 0.8f;
        } else if (imp->tire[ii].touch) {
            imp->tire[ii].rebound *= 0.99;
        } else {
            imp->tire[ii].rebound *= 0.997f;
        }
    }
}

/*
================
imp_steer

Lets the player drive the car: down is the accelerator, left and right steer
================
*/
void imp_steer(StImpara *imp, int player)
{
    int PAD;

    PAD = player == 0 ? pad1 : pad2;

    if ((PAD & SCE_PADLdown) && imp->accel < 13.888889f) {
        imp->accel += 0.046296292f;
    } else if (imp->accel > 0.0f) {
        imp->accel *= 0.993f;
    }

    if ((PAD & SCE_PADLleft) && imp->steer > -PI / 5.0f) {
        imp->steer -= PI / 150.0f;
        if (imp->steer > 0.0f) {
            imp->steer -= PI / 150.0f;
        }
    } else if ((PAD & SCE_PADLright) && imp->steer < PI / 5.0f) {
        imp->steer += PI / 150.0f;
        if (imp->steer < 0.0f) {
            imp->steer += PI / 150.0f;
        }
    } else if (imp->steer < 0.0f) {
        imp->steer += PI / 300.0f;
    } else if (imp->steer > 0.0f) {
        imp->steer -= PI / 300.0f;
    }

    imp_steerMove(imp);
}

/*
================
imp_steerMove

Turns the tyres, steers the front ones and moves the car on, for its present speed and steering angle
================
*/
void imp_steerMove(StImpara *imp)
{
    StVector4 euler;
    StVector4 add;
    StVector4 rear_pnt;
    StVector4 mpnt;
    StVector4 center;
    float toAng;
    float RearToHeadAng;
    float steer_y;
    float tire_rot;    // our name

    imp->steer_look += (imp->steer - imp->steer_look) * 0.05f;

    tire_rot = imp->accel / (29.1f * PI) * 2.0 * PI;
    imp->ctrl_obj[OT_tire_fl]->qrot = qtRotateX(imp->ctrl_obj[OT_tire_fl]->qrot, tire_rot);
    imp->ctrl_obj[OT_tire_fr]->qrot = qtRotateX(imp->ctrl_obj[OT_tire_fr]->qrot, tire_rot);
    imp->ctrl_obj[OT_tire_rl]->qrot = qtRotateX(imp->ctrl_obj[OT_tire_rl]->qrot, -tire_rot);
    imp->ctrl_obj[OT_tire_rr]->qrot = qtRotateX(imp->ctrl_obj[OT_tire_rr]->qrot, -tire_rot);

    euler = qtToEuler(imp->arm[1].ppt_obj->qrot);
    euler.y = imp->steer_look;
    imp->arm[1].ppt_obj->qrot = qtFromEuler(euler);
    euler = qtToEuler(imp->arm[0].ppt_obj->qrot);
    euler.y = imp->steer_look;
    imp->arm[0].ppt_obj->qrot = qtFromEuler(euler);

    sceVu0InterVector(&mpnt.x, &imp->tire[0].pos.x, &imp->tire[1].pos.x, 0.5f);
    mpnt.y = 0.0f;
    sceVu0InterVector(&rear_pnt.x, &imp->tire[2].pos.x, &imp->tire[3].pos.x, 0.5f);
    rear_pnt.y = 0.0f;
    center.x = imp->ctrl_obj[OT_root]->pos.x;
    center.y = 0.0f;
    center.z = imp->ctrl_obj[OT_root]->pos.z;
    vecDistance(&center, &rear_pnt);
    vecDistance(&mpnt, &rear_pnt);

    imp->heading = atan2f(mpnt.x - rear_pnt.x, mpnt.z - rear_pnt.z);
    steer_y = imp->heading + imp->steer;
    if (steer_y > PI * 2.0f) {
        steer_y -= PI * 2.0f;
    }
    if (steer_y < -PI * 2.0f) {
        steer_y += PI * 2.0f;
    }

    add.x = sinf(steer_y) * imp->accel;
    add.y = 0.0f;
    add.z = cosf(steer_y) * imp->accel;
    sceVu0AddVector(&mpnt.x, &mpnt.x, &add.x);
    RearToHeadAng = atan2f(mpnt.x - rear_pnt.x, mpnt.z - rear_pnt.z);
    toAng = atan2f(mpnt.x - imp->ctrl_obj[OT_root]->pos.x, mpnt.z - imp->ctrl_obj[OT_root]->pos.z);

    imp->ctrl_obj[OT_root]->qrot = qtRotateY(imp->ctrl_obj[OT_root]->qrot, RearToHeadAng - imp->heading);

    imp->ctrl_obj[OT_root]->pos.x += sinf(toAng) * imp->accel;
    imp->ctrl_obj[OT_root]->pos.z += cosf(toAng) * imp->accel;
}

/*
================
imp_steerPos

Drives the car toward the place (xx, zz) with speed accel
================
*/
void imp_steerPos(StImpara *imp, float xx, float zz, float accel)
{
    StVector4 rear_pnt;
    StVector4 mpnt;
    StVector4 center;
    float route;
    float sub_head;
    StVector4 v4_head;    // nothing reads it
    StVector4 v4_route;

    v4_route.x = xx - imp->ctrl_obj[OT_root]->pos.x;
    v4_route.y = 0.0f;
    v4_route.z = zz - imp->ctrl_obj[OT_root]->pos.z;
    route = atan2f(v4_route.x, v4_route.z);

    imp->accel = accel;

    sceVu0InterVector(&mpnt.x, &imp->tire[0].pos.x, &imp->tire[1].pos.x, 0.5f);
    mpnt.y = 0.0f;
    sceVu0InterVector(&rear_pnt.x, &imp->tire[2].pos.x, &imp->tire[3].pos.x, 0.5f);
    rear_pnt.y = 0.0f;
    center.x = imp->ctrl_obj[OT_root]->pos.x;
    center.y = 0.0f;
    center.z = imp->ctrl_obj[OT_root]->pos.z;
    vecDistance(&center, &rear_pnt);
    vecDistance(&mpnt, &rear_pnt);

    imp->heading = atan2f(mpnt.x - rear_pnt.x, mpnt.z - rear_pnt.z);
    v4_head.x = mpnt.x - rear_pnt.x;
    v4_head.y = 0.0f;
    v4_head.z = mpnt.z - rear_pnt.z;

    sub_head = route - imp->heading;
    if (sub_head > PI) {
        sub_head += -PI * 2.0f;
    }
    if (sub_head < -PI) {
        sub_head += PI * 2.0f;
    }

    if (sub_head < imp->steer && imp->steer > -PI / 5.0f) {
        if (imp->steer_spd > 0.0f) {
            imp->steer_spd -= PI / 45.0f / 15.0f * 2.0f;
        } else if (imp->steer_spd > -PI / 45.0f) {
            imp->steer_spd -= PI / 45.0f / 15.0f;
        }
    } else if (sub_head > imp->steer && imp->steer < PI / 5.0f) {
        if (imp->steer_spd < 0.0f) {
            imp->steer_spd += PI / 45.0f / 15.0f * 2.0f;
        } else if (imp->steer_spd < PI / 45.0f) {
            imp->steer_spd += PI / 45.0f / 15.0f;
        }
    } else {
        imp->steer_spd = 0.0f;
        if (imp->steer < 0.0f) {
            imp->steer += PI / 300.0f;
        } else if (imp->steer > 0.0f) {
            imp->steer -= PI / 300.0f;
        }
    }

    imp->steer += imp->steer_spd;
    imp_steerMove(imp);
}

/*
================
imp_posture

One frame of the car in the test. Left and right choose where its weight lies.
================
*/
void imp_posture(StImpara *imp, int player)
{
    int ii;
    int TRG;    // our name
    static float steer_test = 0.0f;    // nothing reads it

    TRG = player == 0 ? trg1 : trg2;
    imp->hop_mode = Pad_selLR(TRG, imp->hop_mode, 0, 2);
    imp_ctrl_by_tirePos(imp);

    imp_calcTire(imp);
    imp_set_Tire_touch(imp);
    imp_set_Tire_low(imp);
    if (imp->tire[imp->low[0]].pos.y > imp->tire[imp->low[0]].ground_y) {
        imp->ctrl_obj[OT_root]->pos.y -= imp->tire[imp->low[0]].pos.y - imp->tire[imp->low[0]].ground_y;
        imp->mov_spd.y *= 0.0f;
    } else if (imp->mov_spd.y > 0.0f && imp->tire[imp->low[0]].pos.y - imp->tire[imp->low[0]].ground_y > -1.0f) {
        imp->ctrl_obj[OT_root]->pos.y -= imp->tire[imp->low[0]].pos.y - imp->tire[imp->low[0]].ground_y;
        imp->mov_spd.y *= 0.0f;
    }

    imp_calcTire(imp);
    imp->hit_old = imp->hit;
    for (ii = 0; ii < 4; ii++) {
        imp->tire[ii].pos_old = imp->tire[ii].pos;
        imp->tire[ii].hit_old = imp->tire[ii].hit;
    }
}
