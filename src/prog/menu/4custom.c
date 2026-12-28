// 4custom.c -- the parts of a car that the player can change. The scene of a car has all its variants as objects, and flag 0x10 hides those that
// aren't fitted; a StCustomObj says which objects and pictures belong to which part. Wheels are scenes of their own (StCustomTire), one for the front
// and one for the rear.

#include "common.h"

enum ENUM_PARTS_ID {
    kHYDRAULICS = 0,
    kBATTERY = 1,
    kENGIN = 2,
    kWHELL = 3,
    kFRONT_CUSTOM = 4,
    kREAR_CUSTOM = 5,
    kFRONT_PAINT = 6,
    kSIDE_PAINT = 7,
    kREAR_PAINT = 8,
    kBODY_COLOR = 9,
    kFENDER_SKIRT = 10,
    kCHOPED_ROOF = 11,
    kACCESSARY = 12,
    kCONTINENTAL_KID = 13,
    kSUSPENSION = 14,
    kANTENNA = 15,
    kPERFORMANCE_F = 16,
    kPERFORMANCE_R = 17,
    kPAINT_TOOL = 18
};

StCustomObj tCustomImp61 = {
    {
        { 0 },
        { 108, 111, 108, 111 },
        { 112, 112, 109, 109 }
    },
    {
        { 189, 189, 198 },
        { 191, 191, 199 }
    }, 103, { 0 }, { 114, 115, 209, 209, 209 },
    { 88, 89, 90, 91, 92, 93, 94, 95 }, { 167, 168, 168, 169, 169, 170, 170, 171, 171 }, { 0 },
    {
        { 0 },
        { 173, 176, 173, 176 },
        { 173, 176, 173, 176 },
        { 172, 175, 173, 176 },
        { 172, 175, 173, 176 },
        { 174, 177, 174, 177 },
        { 174, 177, 174, 177 },
        { 173, 176, 174, 177 },
        { 173, 176, 174, 177 }
    },
    { 0 }, 4, { 30, 36, 42, 48 }, 1, { 87, 87, 87, 87 }, { 0 },
    {
        14, 194, 195, 16, 107, 110, 197, 113, 115, 198, 199, 114, 198, 198, 198, 198, 198, 198, 198, 198, 198, 198,
        198, 198, 198
    },
    { 0 }, { 179, 180, 124, 126, 128, 130, 178, 182, 184, 185, 183, 186, 187, 188, 181, 190, 192, 192, 192, 192 },
    {
        { 189, 190 },
        { 191, 192 }
    },
    {
        { 0 },
        { 111, 186, 184 },
        { 112, 187, 185 }
    }, 5, { 56, 63, 49, 77, 81 },
    { 114, 209, 114, 209, 209 }
};
StCustomObj tCustomImp63 = {
    {
        { 0 },
        { 19, 25 },
        { 108, 108, 107, 107 }
    },
    {
        { 181, 181, 186 },
        { 179, 179, 187 }
    }, 103, { 0 }, { 111, 112, 197, 197, 197 },
    { 81, 82, 83, 84, 85, 87, 86, 88 }, { 156, 157, 157, 158, 158, 159, 159, 160, 160 }, { 0 },
    {
        { 0 },
        { 164, 167, 164, 167 },
        { 164, 167, 164, 167 },
        { 163, 166, 164, 167 },
        { 163, 166, 164, 167 },
        { 165, 168, 165, 168 },
        { 165, 168, 165, 168 },
        { 164, 167, 165, 168 },
        { 164, 167, 165, 168 }
    },
    { 0 }, 2, { 47, 52 }, 1, { 59, 59 }, { 0 },
    {
        18, 24, 185, 110, 112, 35, 38, 67, 68, 75, 76, 90, 90, 109, 184, 187, 186, 111, 186, 186, 186, 186, 186,
        186, 186
    },
    { 0 }, { 20, 175, 183, 26, 176, 172, 178, 177, 173, 174, 170, 171, 169, 180, 182, 182, 182, 182, 182, 182 },
    {
        { 181, 182 },
        { 179, 180 }
    },
    {
        { 0 },
        { 25, 26, 20 },
        { 108, 176, 175 }
    }, 5, { 79, 80, 70, 78, 60 },
    { 111, 197, 111, 197, 111 }
};
StCustomObj tCustomImp64 = {
    {
        { 0 },
        { 35, 41 },
        { 101, 168, 100, 167 }
    },
    {
        { 170, 170, 179 },
        { 172, 172, 180 }
    }, 96, { 0 }, { 104, 105, 192, 192, 192 },
    { 84, 85, 86, 87, 88, 89, 90, 91 }, { 93, 150, 150, 151, 151, 152, 152, 94, 94 }, { 0 },
    {
        { 0 },
        { 154, 157, 154, 157 },
        { 154, 157, 154, 157 },
        { 153, 156, 154, 157 },
        { 153, 156, 154, 157 },
        { 155, 158, 155, 158 },
        { 155, 158, 155, 158 },
        { 154, 157, 155, 158 },
        { 154, 157, 155, 158 }
    },
    { 0 }, 2, { 62, 64 }, 1, { 70, 70 }, { 0 },
    {
        12, 15, 181, 182, 102, 103, 34, 40, 44, 45, 105, 106, 174, 180, 179, 104, 104, 104, 104, 104, 104, 104,
        104, 104, 104
    },
    { 0 }, { 19, 160, 161, 165, 166, 36, 167, 163, 42, 168, 164, 162, 169, 159, 171, 173, 173, 173, 173, 173 },
    {
        { 170, 171 },
        { 172, 173 }
    },
    {
        { 0 },
        { 41, 42, 36 },
        { 101, 168, 167 }
    }, 5, { 76, 81, 82, 83, 71 },
    { 104, 192, 104, 192, 192 }
};
StCustomObj tCustomImp59 = {
    {
        { 0 },
        { 59, 63, 59, 63 },
        { 65, 65, 61, 61 }
    },
    {
        { 72, 72, 163 },
        { 74, 74, 164 }
    }, 92, { 0 }, { 68, 69, 69, 151, 151 },
    { 82, 83, 84, 85, 86, 87, 88, 89 }, { 140, 140, 140, 141, 141, 142, 142, 143, 143 }, { 0 },
    {
        { 0 },
        { 12, 18, 12, 18 },
        { 12, 18, 12, 18 },
        { 12, 18, 10, 16 },
        { 12, 18, 10, 16 },
        { 11, 17, 11, 17 },
        { 11, 17, 11, 17 },
        { 10, 16, 11, 17 },
        { 10, 16, 11, 17 }
    },
    { 0 }, 1, { 31, 31, 31, 31 }, 1, { 38, 38, 38, 38 }, { 0 },
    {
        147, 148, 162, 67, 68, 151, 152, 150, 145, 146, 90, 90, 144, 163, 164, 149, 149, 149, 149, 149, 149, 149,
        149, 149, 149
    },
    { 0 }, { 56, 60, 62, 57, 64, 66, 71, 55, 55, 58, 40, 46, 51, 39, 73, 75, 75, 75, 75, 75 },
    {
        { 72, 73 },
        { 74, 75 }
    },
    {
        { 0 },
        { 63, 64, 60 },
        { 65, 66, 62 }
    }, 5, { 79, 80, 77, 78, 76 },
    { 69, 151, 68, 68, 68 }
};
StCustomObj *ptCustomObj[5] = { &tCustomImp61, &tCustomImp63, &tCustomImp64, &tCustomImp59, NULL };
int etc_obj_id[4] = { 0, 0, 0, 0 };
int customTire_bin_tbl[] = {
    kFN_CAR_WHEEL1_NORMAL_BIN, kFN_CAR_WHEEL1_G_BG_G_BIN, kFN_CAR_WHEEL1_G_BS_G_BIN, kFN_CAR_WHEEL1_G_G_G_BIN, kFN_CAR_WHEEL1_G_G_K_BIN,
    kFN_CAR_WHEEL1_G_G_S_BIN, kFN_CAR_WHEEL1_G_K_G_BIN, kFN_CAR_WHEEL1_G_K_K_BIN, kFN_CAR_WHEEL1_G_KG_G_BIN, kFN_CAR_WHEEL1_G_KS_G_BIN,
    kFN_CAR_WHEEL1_G_S_G_BIN, kFN_CAR_WHEEL1_G_S_S_BIN, kFN_CAR_WHEEL1_K_G_G_BIN, kFN_CAR_WHEEL1_K_G_K_BIN, kFN_CAR_WHEEL1_K_K_G_BIN,
    kFN_CAR_WHEEL1_1_K_K_K_BIN, kFN_CAR_WHEEL1_1_K_K_S_BIN, kFN_CAR_WHEEL1_1_K_S_K_BIN, kFN_CAR_WHEEL1_1_K_S_S_BIN, kFN_CAR_WHEEL1_1_S_BG_S_BIN,
    kFN_CAR_WHEEL1_1_S_BS_S_BIN, kFN_CAR_WHEEL1_1_S_G_G_BIN, kFN_CAR_WHEEL1_1_S_G_S_BIN, kFN_CAR_WHEEL1_1_S_K_K_BIN, kFN_CAR_WHEEL1_1_S_K_S_BIN,
    kFN_CAR_WHEEL1_1_S_KG_S_BIN, kFN_CAR_WHEEL1_1_S_KS_S_BIN, kFN_CAR_WHEEL1_1_S_S_G_BIN, kFN_CAR_WHEEL1_1_S_S_K_BIN, kFN_CAR_WHEEL1_1_S_S_S_BIN,
    kFN_CAR_WHEEL2_G_BG_G_BIN, kFN_CAR_WHEEL2_G_BS_G_BIN, kFN_CAR_WHEEL2_G_G_G_BIN, kFN_CAR_WHEEL2_G_G_K_BIN, kFN_CAR_WHEEL2_G_G_S_BIN,
    kFN_CAR_WHEEL2_G_K_G_BIN, kFN_CAR_WHEEL2_G_K_K_BIN, kFN_CAR_WHEEL2_G_KG_G_BIN, kFN_CAR_WHEEL2_G_KS_G_BIN, kFN_CAR_WHEEL2_G_S_G_BIN,
    kFN_CAR_WHEEL2_G_S_S_BIN, kFN_CAR_WHEEL2_K_K_K_BIN, kFN_CAR_WHEEL2_K_G_G_BIN, kFN_CAR_WHEEL2_K_G_K_BIN, kFN_CAR_WHEEL2_K_K_G_BIN,
    kFN_CAR_WHEEL2_1_K_K_S_BIN, kFN_CAR_WHEEL2_1_K_S_K_BIN, kFN_CAR_WHEEL2_1_K_S_S_BIN, kFN_CAR_WHEEL2_1_S_BG_S_BIN, kFN_CAR_WHEEL2_1_S_BS_S_BIN,
    kFN_CAR_WHEEL2_1_S_G_G_BIN, kFN_CAR_WHEEL2_1_S_G_S_BIN, kFN_CAR_WHEEL2_1_S_K_K_BIN, kFN_CAR_WHEEL2_1_S_K_S_BIN, kFN_CAR_WHEEL2_1_S_KG_S_BIN,
    kFN_CAR_WHEEL2_1_S_KS_S_BIN, kFN_CAR_WHEEL2_1_S_S_G_BIN, kFN_CAR_WHEEL2_1_S_S_K_BIN, kFN_CAR_WHEEL2_1_S_S_S_BIN, kFN_CAR_WHEEL3_BRACK_BIN,
    kFN_CAR_WHEEL3_GOLD_BIN, kFN_CAR_WHEEL3_SILVER_BIN, kFN_CAR_WHEEL4_B_G_BIN, kFN_CAR_WHEEL4_B_S_BIN, kFN_CAR_WHEEL4_GOLD_BIN,
    kFN_CAR_WHEEL4_R_G_BIN, kFN_CAR_WHEEL4_R_S_BIN, kFN_CAR_WHEEL4_SILVER_BIN, kFN_CAR_WHEEL5_BLACK_BIN, kFN_CAR_WHEEL5_GOLD_BIN,
    kFN_CAR_WHEEL5_SILVER_BIN, kFN_CAR_WHEEL6_BLACK_BIN, kFN_CAR_WHEEL6_BULE_BIN, kFN_CAR_WHEEL6_RED_BIN
};
int wickTbl[] = { 1, 11, 7, 11, 11, 7, 11, 3, 6, 3, 3 };
StCustomTire tCtmTire_1P;
StCAROBJ tCarCon_1P;
StCAROBJ tCarCon_2P;

/*
================
getWheel_number

The number of a wheel in customTire_bin_tbl[]: the wheels stand there one after the other, each with all its colours, `wick_nb`
================
*/
int getWheel_number(int wheel_nb, int wick_nb)
{
    int wheelID;
    int ii;

    wheelID = 0;
    for (ii = 0; ii < wheel_nb; ii++) {
        wheelID += getMaxWheelWickNum(ii);
    }
    return wheelID + wick_nb;
}

/*
================
getMaxWheelWickNum

How many colours a wheel has
================
*/
int getMaxWheelWickNum(int wheel_nb)
{
    return wickTbl[wheel_nb];
}

/*
================
CustomTire_init

no wheels of another make
================
*/
void CustomTire_init(StCustomTire *ptCtmTire)
{
    nbReadSg_init(&ptCtmTire->tNbSG_TF);
    nbReadSg_init(&ptCtmTire->tNbSG_TR);
    ptCtmTire->grp_tf = 0;
    ptCtmTire->grp_tr = 0;
    ptCtmTire->pSG_car = NULL;
    ptCtmTire->flag = 0;
}

/*
================
CustomTire_read

Reads the wheels `partsID` (getWheel_number()) at once
================
*/
void CustomTire_read(StCustomTire *ptCtmTire, int partsID, int picGrp_front, int picGrp_rear)
{
    int front_bin_id;

    front_bin_id = customTire_bin_tbl[partsID];
    ptCtmTire->grp_tf = picGrp_front;
    ptCtmTire->flag = 2;
    ptCtmTire->wheel_id = partsID;
    ptCtmTire->grp_tr = picGrp_rear;
    SG_read_init(&ptCtmTire->tSG_tf, front_bin_id + 1, picGrp_front, front_bin_id);
    SG_read_init(&ptCtmTire->tSG_tr, front_bin_id + 1, picGrp_rear, front_bin_id);
    ptCtmTire->readType = 0;
}

/*
================
CustomTire_nbRead

Reads them while the game goes on: `flag` is 2 when they are there. `playerID` isn't used
================
*/
void CustomTire_nbRead(StCustomTire *ptCtmTire, int playerID, int partsID, int picGrp_front, int picGrp_rear)
{
    StEvCtmTireRead *eve;

    eve = (StEvCtmTireRead *) Event_request(sizeof(StEvCtmTireRead), Ev_CustomTire_nbRead, 0x8000);    // BUG: not tested for NULL
    ptCtmTire->grp_tf = picGrp_front;
    ptCtmTire->grp_tr = picGrp_rear;
    ptCtmTire->flag = 1;
    ptCtmTire->wheel_id = partsID;
    eve->CtmTire = ptCtmTire;
    eve->progress = 0;
    eve->front_bin_id = customTire_bin_tbl[partsID];
    eve->rear_bin_id = customTire_bin_tbl[partsID];
    ptCtmTire->readType = 1;
}

int loopCnt = 0;

/*
================
Ev_CustomTire_nbRead

Front, rear, and then 20 frames more
================
*/
void Ev_CustomTire_nbRead(StEvCtmTireRead *evTire)
{
    StCustomTire *ptCtmTire;

    ptCtmTire = evTire->CtmTire;
    switch (evTire->progress) {
    case 0:
        nbReadSg_read(&ptCtmTire->tNbSG_TF, evTire->front_bin_id + 1, evTire->front_bin_id);
        evTire->progress = 1;
        break;
    case 1:
        if (ptCtmTire->tNbSG_TF.progress == 2) {
            nbReadSg_create(&ptCtmTire->tNbSG_TF, &ptCtmTire->tSG_tf, ptCtmTire->grp_tf);
            evTire->progress = 2;
        }
        break;
    case 2:
        nbReadSg_read(&ptCtmTire->tNbSG_TR, evTire->rear_bin_id + 1, evTire->rear_bin_id);
        evTire->progress = 3;
        break;
    case 3:
        if (ptCtmTire->tNbSG_TR.progress == 2) {
            nbReadSg_create(&ptCtmTire->tNbSG_TR, &ptCtmTire->tSG_tr, ptCtmTire->grp_tr);
            evTire->progress = 4;
        }
        break;
    case 4:
        if (loopCnt++ >= 20) {
            loopCnt = 0;
            ptCtmTire->flag = 2;
            evTire->eve.flag = 0;
        }
        break;
    }
}

/*
================
CustomTire_reCreate

Frees the wheels and makes them anew, from the files in memory or from the disc
================
*/
void CustomTire_reCreate(StCustomTire *ptCtmTire)
{
    if (ptCtmTire->flag == 0) {
        return;
    }
    SG_destroy(&ptCtmTire->tSG_tf);
    SG_destroy(&ptCtmTire->tSG_tr);
    Image_deleteGroup(ptCtmTire->grp_tf);
    Image_deleteGroup(ptCtmTire->grp_tr);
    if (ptCtmTire->readType == 1) {
        nbReadSg_create(&ptCtmTire->tNbSG_TF, &ptCtmTire->tSG_tf, ptCtmTire->grp_tf);
        nbReadSg_create(&ptCtmTire->tNbSG_TR, &ptCtmTire->tSG_tr, ptCtmTire->grp_tr);
    } else {
        CustomTire_read(ptCtmTire, ptCtmTire->wheel_id, ptCtmTire->grp_tf, ptCtmTire->grp_tr);
    }
}

/*
================
CustomTire_destroy

throws the wheels away, and what was read of them
================
*/
void CustomTire_destroy(StCustomTire *ptCtmTire)
{
    if (ptCtmTire->flag != 0) {
        SG_destroy(&ptCtmTire->tSG_tf);
        SG_destroy(&ptCtmTire->tSG_tr);
        if (ptCtmTire->readType == 1) {
            nbReadSg_destroy(&ptCtmTire->tNbSG_TF);
            nbReadSg_destroy(&ptCtmTire->tNbSG_TR);
        }
        CustomTire_init(ptCtmTire);
    }
}

/*
================
CustomTire_reDef

Puts the wheels, when they are there, on the car `pSG_Car` in the place of its own
================
*/
void CustomTire_reDef(StCustomTire *ptTire, StSG *pSG_Car)
{
    int ii;
    int obj_id;
    StObj3D *tbl[20];

    if (ptTire->flag != 0) {
        ptTire->pSG_car = pSG_Car;
        ptTire->flag = 3;
        imp_ctrl_obj_init(pSG_Car, tbl);
        ptTire->Tire_obj[0] = tbl[OT_tire_fl];
        ptTire->Tire_obj[1] = tbl[OT_tire_fr];
        ptTire->Tire_obj[2] = tbl[OT_tire_rl];
        ptTire->Tire_obj[3] = tbl[OT_tire_rr];
        getCtmTireLR_Obj(&ptTire->tSG_tf, &ptTire->CtmTire_obj[0]);
        getCtmTireLR_Obj(&ptTire->tSG_tr, &ptTire->CtmTire_obj[2]);
        getCtmTireObjID(&ptTire->tSG_tf, &ptTire->ctmObjID[0]);
        getCtmTireObjID(&ptTire->tSG_tr, &ptTire->ctmObjID[2]);
        NormalTire_NoIndication(ptTire, pSG_Car);
        for (ii = 0; ii < 2; ii++) {
            int jd = ii + 2;    // our name

            obj_id = *(ptTire->ctmObjID + ii);
            ptTire->tSG_tf.obj[obj_id].flag |= 0x40000000;
            obj_id = *(ptTire->ctmObjID + jd);
            ptTire->tSG_tr.obj[obj_id].flag |= 0x40000000;
        }
    }
}

/*
================
NormalTire_NoIndication

Hides the car's own wheels with everything on them
================
*/
void NormalTire_NoIndication(StCustomTire *ptTire, StSG *pSG_Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        ptTire->Tire_obj[ii]->flag |= 0x10;
        object_NoIndication(pSG_Car, ptTire->Tire_obj[ii]->my_id);
    }
}

/*
================
object_NoIndication

Hides all objects that belong to `oya_obj`, and those that belong to them
================
*/
void object_NoIndication(StSG *pSG, int oya_obj)
{
    int ii;
    int num_child_obj;
    int num_obj;

    num_child_obj = pSG->tScnf.data[oya_obj].num_child;
    num_obj = pSG->num_obj;
    ii = 0;
    if (num_obj > 0) {
        while (1) {
            if (pSG->tScnf.data[ii].oya_id == oya_obj) {
                pSG->obj[ii].flag |= 0x10;
                if (pSG->tScnf.data[ii].num_child != 0) {
                    object_NoIndication(pSG, ii);
                }
                num_child_obj--;
            }
            if (num_child_obj == 0) {
                break;
            }
            ii++;
            if (ii >= num_obj) {
                break;
            }
        }
    }
}

/*
================
CustomTire_disp

Draws the wheels where the car's own wheels are now
================
*/
void CustomTire_disp(StCustomTire *ptTire)
{
    int ii;
    int obj_id;

    if (ptTire->flag == 3) {
        for (ii = 0; ii < 2; ii++) {
            memcpy((*(ptTire->CtmTire_obj + ii))->pEntryWork[0]->local_world, ptTire->Tire_obj[ii]->pEntryWork[0]->local_world,
                    sizeof(sceVu0FMATRIX));
            memcpy((*(ptTire->CtmTire_obj + ii))->pEntryWork[1]->local_world, ptTire->Tire_obj[ii]->pEntryWork[1]->local_world,
                    sizeof(sceVu0FMATRIX));
            memcpy((*(ptTire->CtmTire_obj + ii + 2))->pEntryWork[0]->local_world, ptTire->Tire_obj[ii + 2]->pEntryWork[0]->local_world,
                    sizeof(sceVu0FMATRIX));
            memcpy((*(ptTire->CtmTire_obj + ii + 2))->pEntryWork[1]->local_world, ptTire->Tire_obj[ii + 2]->pEntryWork[1]->local_world,
                    sizeof(sceVu0FMATRIX));
            obj_id = *(ptTire->ctmObjID + ii);
            Obj3D_calc3D(&ptTire->tSG_tf.obj[obj_id]);
            obj_id = *(ptTire->ctmObjID + ii + 2);
            Obj3D_calc3D(&ptTire->tSG_tr.obj[obj_id]);
        }
        SG_draw(&ptTire->tSG_tr, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
        SG_draw(&ptTire->tSG_tf, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
    }
}

/*
================
getCtmTireLR_Obj

Finds the left and the right wheel in a scene of wheels. They are the objects that belong to nothing, and what belongs to them says on which side they
are.
================
*/
void getCtmTireLR_Obj(StSG *pSG, StObj3D **tbl)
{
    int oyaObj;
    int kk;

    for (oyaObj = 0; oyaObj < pSG->num_obj; oyaObj++) {
        if (pSG->tScnf.data[oyaObj].oya_id == -1) {
            for (kk = 0; kk < pSG->num_obj; kk++) {
                if (pSG->tScnf.data[kk].oya_id == oyaObj) {
                    if (pSG->tScnf.data[kk].pos.x > 0.0f) {
                        tbl[0] = &pSG->obj[oyaObj];
                    } else if (pSG->tScnf.data[kk].pos.x < 0.0f) {
                        tbl[1] = &pSG->obj[oyaObj];
                    }
                }
            }
        }
    }
}

/*
================
getCtmTireObjID

The same, with the numbers of the objects
================
*/
void getCtmTireObjID(StSG *pSG, int *tbl)
{
    int oyaObj;
    int kk;

    for (oyaObj = 0; oyaObj < pSG->num_obj; oyaObj++) {
        if (pSG->tScnf.data[oyaObj].oya_id == -1) {
            for (kk = 0; kk < pSG->num_obj; kk++) {
                if (pSG->tScnf.data[kk].oya_id == oyaObj) {
                    if (pSG->tScnf.data[kk].pos.x > 0.0f) {
                        tbl[0] = oyaObj;
                    } else if (pSG->tScnf.data[kk].pos.x < 0.0f) {
                        tbl[1] = oyaObj;
                    }
                }
            }
        }
    }
}

/*
================
customTextureId_search

Finds the pictures of the parts in a car's scene. The types 301 and up are samples: their pictures are those of the engine, the hydraulics, the
antenna and the trim.
================
*/
void customTextureId_search(StSG *ptSG, int car_type)
{
    int ii;
    int kk;
    int id;
    StCustomObj *pCtmObj;

    pCtmObj = ptCustomObj[car_type];
    for (ii = 0; ii < ptSG->num_obj; ii++) {
        if (ptSG->tScnf.data[ii].object_type == 18 || (ptSG->tScnf.data[ii].object_type == 301 || ptSG->tScnf.data[ii].object_type == 302)) {
            if (ptSG->tScnf.data[ii].object_type == 18) {
                pCtmObj->enjin_tex_id[0] = ptSG->tScnf.data[ii].tex_id0;
            } else {
                id = ptSG->tScnf.data[ii].object_type - 300;
                pCtmObj->enjin_tex_id[id] = ptSG->tScnf.data[ii].tex_id0;
            }
        }
        if (ptSG->tScnf.data[ii].object_type >= 303 && ptSG->tScnf.data[ii].object_type <= 305) {
            id = ptSG->tScnf.data[ii].object_type - 303;
            if (id == 0) {
                pCtmObj->hydr_tex_id[0] = ptSG->tScnf.data[ii].tex_id0;
            } else {
                for (kk = id; kk < 9; kk += 2) {
                    pCtmObj->hydr_tex_id[kk] = ptSG->tScnf.data[ii].tex_id0;
                }
            }
        }
        if (ptSG->tScnf.data[ii].object_type >= 306 && ptSG->tScnf.data[ii].object_type <= 308) {
            id = ptSG->tScnf.data[ii].object_type - 306;
            if (id == 0) {
                pCtmObj->antena_tex_id[0] = pCtmObj->mole_tex_id[0] = ptSG->tScnf.data[ii].tex_id0;
            } else {
                for (kk = id; kk < 9; kk += 2) {
                    pCtmObj->antena_tex_id[kk] = ptSG->tScnf.data[ii].tex_id0;
                }
                pCtmObj->mole_tex_id[id] = ptSG->tScnf.data[ii].tex_id0;
            }
        }
        if (ptSG->tScnf.data[ii].object_type >= 309) {
            id = ptSG->tScnf.data[ii].object_type - 309;
            pCtmObj->myural_tex_id[id] = ptSG->tScnf.data[ii].tex_id0;
        }
    }
}

/*
================
get_parts_ID

Which part a car has at the place `parts_Nb`, a kHYDRAULICS ... number. The last stages at the front and at the rear have variants, which go on
counting.
================
*/
int get_parts_ID(StGameTitle_TuneStatus *tTuneStatus, int parts_Nb)
{
    int parts_ID;

    parts_ID = 0;
    switch (parts_Nb) {
    case kHYDRAULICS:
        parts_ID = tTuneStatus->hydr;
        break;
    case kBATTERY:
        parts_ID = tTuneStatus->battery;
        break;
    case kENGIN:
        parts_ID = tTuneStatus->engin;
        break;
    case kWHELL:
        parts_ID = tTuneStatus->wheel;
        break;
    case kFRONT_CUSTOM:
        parts_ID = tTuneStatus->TF_level_front + tTuneStatus->TF_lv4;
        break;
    case kREAR_CUSTOM:
        parts_ID = tTuneStatus->TF_level_rear + tTuneStatus->TF_lv5;
        break;
    case kFRONT_PAINT:
        parts_ID = tTuneStatus->paint[0];
        break;
    case kSIDE_PAINT:
        parts_ID = tTuneStatus->paint[1];
        break;
    case kREAR_PAINT:
        parts_ID = tTuneStatus->paint[2];
        break;
    case kBODY_COLOR:
        parts_ID = tTuneStatus->body_color;
        break;
    case kFENDER_SKIRT:
        parts_ID = tTuneStatus->fender_skirt;
        break;
    case kCHOPED_ROOF:
        parts_ID = tTuneStatus->choped;
        break;
    case kACCESSARY:
        parts_ID = tTuneStatus->accessary;
        break;
    case kCONTINENTAL_KID:
        parts_ID = tTuneStatus->c_kit;
        break;
    case kSUSPENSION:
        parts_ID = tTuneStatus->suspension;
        break;
    case kANTENNA:
        parts_ID = tTuneStatus->antenna;
        break;
    case kPERFORMANCE_F:
        parts_ID = tTuneStatus->etc_front;
        break;
    case kPERFORMANCE_R:
        parts_ID = tTuneStatus->etc_rear;
        break;
    }
    return parts_ID;
}

/*
================
set_parts_ID

Writes down which part a car has at the place `parts_Nb`, counted as get_parts_ID() does
================
*/
void set_parts_ID(StGameTitle_TuneStatus *tTuneStatus, int parts_Nb, int parts_ID)
{
    switch (parts_Nb) {
    case kHYDRAULICS:
        tTuneStatus->hydr = parts_ID;
        break;
    case kBATTERY:
        tTuneStatus->battery = parts_ID;
        break;
    case kENGIN:
        tTuneStatus->engin = parts_ID;
        break;
    case kWHELL:
        tTuneStatus->wheel = parts_ID;
        break;
    case kFRONT_CUSTOM:
        tTuneStatus->TF_level_front = parts_ID;
        if (parts_ID >= 4) {
            tTuneStatus->TF_level_front = 4;
            tTuneStatus->TF_lv4 = parts_ID - 4;
        }
        break;
    case kREAR_CUSTOM:
        tTuneStatus->TF_level_rear = parts_ID;
        if (parts_ID >= 5) {
            tTuneStatus->TF_level_rear = 5;
            tTuneStatus->TF_lv5 = parts_ID - 5;
        }
        break;
    case kFRONT_PAINT:
        tTuneStatus->paint[0] = parts_ID;
        break;
    case kSIDE_PAINT:
        tTuneStatus->paint[1] = parts_ID;
        break;
    case kREAR_PAINT:
        tTuneStatus->paint[2] = parts_ID;
        break;
    case kBODY_COLOR:
        tTuneStatus->body_color = parts_ID;
        break;
    case kFENDER_SKIRT:
        tTuneStatus->fender_skirt = parts_ID;
        break;
    case kCHOPED_ROOF:
        tTuneStatus->choped = parts_ID;
        break;
    case kACCESSARY:
        tTuneStatus->accessary = parts_ID;
        break;
    case kCONTINENTAL_KID:
        tTuneStatus->c_kit = parts_ID;
        break;
    case kSUSPENSION:
        tTuneStatus->suspension = parts_ID;
        break;
    case kANTENNA:
        tTuneStatus->antenna = parts_ID;
        break;
    case kPERFORMANCE_F:
        tTuneStatus->etc_front = parts_ID;
        break;
    case kPERFORMANCE_R:
        tTuneStatus->etc_rear = parts_ID;
        break;
    }
}

/*
================
setNormalCar

Takes all parts off a car. It looks for the objects where the Impala of 1963 has them. Nothing in the game calls it.
================
*/
void setNormalCar(StSG *ptSG, StGameTitle_TuneStatus *tTuneStatus)
{
    int ii;

    for (ii = 0; ii < 17; ii++) {
        set_parts_ID(tTuneStatus, ii, 0);
        resetCustomObjParts(ptSG, ii, 1);
    }
    Car_refrection(ptSG, 0, 0);
}

/*
================
Car_refrection

Hides, with `equ` 0, or shows what mirrors on the body. What belongs to a part that is hidden stays hidden.
================
*/
void Car_refrection(StSG *ptSG, int equ, int car_type)
{
    int ii;
    int obj_id;
    StCustomObj *pCtmObj;

    pCtmObj = ptCustomObj[car_type];
    if (equ == 0) {
        for (ii = 0; ii < 20; ii++) {
            obj_id = pCtmObj->normal_refrection[ii];
            ptSG->obj[obj_id].flag |= 0x10;
        }
    } else {
        for (ii = 0; ii < 20; ii++) {
            obj_id = pCtmObj->normal_refrection[ii];
            ptSG->obj[obj_id].flag &= ~0x10;
        }
        for (ii = 0; ii < 2; ii++) {
            obj_id = pCtmObj->choped_ref[ii][0];
            if (ptSG->obj[obj_id].flag & 0x10) {
                ptSG->obj[pCtmObj->choped_ref[ii][1]].flag |= 0x10;
            }
        }
        for (ii = 1; ii < 3; ii++) {
            obj_id = pCtmObj->fender_ref[ii][0];
            if (ptSG->obj[obj_id].flag & 0x10) {
                ptSG->obj[pCtmObj->fender_ref[ii][1]].flag |= 0x10;
                ptSG->obj[pCtmObj->fender_ref[ii][2]].flag |= 0x10;
            }
        }
    }
}

/*
================
setCustomCar

Fits all parts of `tTuneStatus` to a car that has just been loaded. Only the first four cars, the Impalas, can be changed.
================
*/
void setCustomCar(StSG *ptSG, StGameTitle_TuneStatus *tTuneStatus, int car_type)
{
    int ii;

    if (car_type >= 0 && car_type <= 3) {
        customTextureId_search(ptSG, car_type);
        for (ii = 0; ii < 17; ii++) {
            SetCustomObjParts(ptSG, ii, get_parts_ID(tTuneStatus, ii), car_type);
        }
        SetCustomObjParts(ptSG, kBODY_COLOR, get_parts_ID(tTuneStatus, kBODY_COLOR), car_type);
    }
}

/*
================
SetCustomObjParts

Fits the variant `detPartsSel` of the part `partsSel`, 0 is none. For the mural that the player has painted it copies his picture into the place of
the last one.
================
*/
void SetCustomObjParts(StSG *ptSG, int partsSel, int detPartsSel, int car_type)
{
    int obj_id;
    int parts_old;
    int ii;
    u_int *Adrs;
    StObj3D *obj;
    int equ;
    StCustomObj *pCtmObj;

    pCtmObj = ptCustomObj[car_type];
    obj = ptSG->obj;
    resetCustomObjParts(ptSG, partsSel, car_type);
    if (detPartsSel == 0) {
        return;
    }

    equ = ~0x10;
    switch (partsSel) {
    case kHYDRAULICS:
        for (ii = 0; ii <= detPartsSel; ii++) {
            obj_id = pCtmObj->hydr_obj_id[ii];
            obj[obj_id].flag &= equ;
            obj[obj_id].tex1_id = pCtmObj->hydr_tex_id[detPartsSel];
        }
        break;
    case kBATTERY:
        for (ii = 1; ii <= detPartsSel; ii++) {
            obj_id = pCtmObj->battery_obj_id[ii];
            obj[obj_id].flag &= equ;
        }
        break;
    case kENGIN:
        obj_id = pCtmObj->enjin_obj_id;
        obj[obj_id].tex1_id = pCtmObj->enjin_tex_id[detPartsSel];
        break;
    case kWHELL:
        break;
    case kFRONT_CUSTOM:
        break;
    case kREAR_CUSTOM:
        break;
    case kFRONT_PAINT:
        if (detPartsSel == kMURAL_USER) {
            Adrs = (u_int *) Image_getImageAddress(Image_getImage(33, 26));
            *(StGameTitle_MuralPaint *) Adrs = tTitleMuralPaint;
        }
        for (ii = 0; ii < pCtmObj->front_obj_num; ii++) {
            obj_id = pCtmObj->front_obj_id[ii];
            obj[obj_id].flag &= equ;
            obj[obj_id].tex1_grp = 33;
            obj[obj_id].tex1_id = detPartsSel - 1;
        }
        break;
    case kSIDE_PAINT:
        if (detPartsSel == kMURAL_USER) {
            Adrs = (u_int *) Image_getImageAddress(Image_getImage(33, 26));
            *(StGameTitle_MuralPaint *) Adrs = tTitleMuralPaint;
        }
        for (ii = 0; ii < pCtmObj->side_obj_num; ii++) {
            obj_id = pCtmObj->sidePnt_obj[ii];
            obj[obj_id].flag &= equ;
            obj[obj_id].tex1_grp = 37;
            obj[obj_id].tex1_id = detPartsSel - 1;
        }
        break;
    case kREAR_PAINT:
        if (detPartsSel == kMURAL_USER) {
            Adrs = (u_int *) Image_getImageAddress(Image_getImage(33, 26));
            *(StGameTitle_MuralPaint *) Adrs = tTitleMuralPaint;
            ImageTrans_vif1entry(&tMuralITrans);
        }
        for (ii = 0; ii < pCtmObj->rear_obj_num; ii++) {
            obj_id = pCtmObj->rear_obj_id[ii];
            obj[obj_id].flag &= equ;
            obj[obj_id].tex1_grp = 33;
            obj[obj_id].tex1_id = detPartsSel - 1;
        }
        break;
    case kBODY_COLOR:
        if (detPartsSel == 0) {
            Car_refrection(ptSG, 0, car_type);
        } else {
            Car_refrection(ptSG, 1, car_type);
        }
        break;
    case kFENDER_SKIRT:
        if (detPartsSel == 1) {
            parts_old = 2;
        } else {
            parts_old = 1;
        }
        obj_id = pCtmObj->fender_ref[parts_old][1];
        if (!(ptSG->obj[obj_id].flag & 0x10)) {
            ptSG->obj[pCtmObj->fender_ref[detPartsSel][1]].flag &= equ;
            ptSG->obj[pCtmObj->fender_ref[detPartsSel][2]].flag &= equ;
            ptSG->obj[pCtmObj->fender_ref[parts_old][1]].flag |= 0x10;
            ptSG->obj[pCtmObj->fender_ref[parts_old][2]].flag |= 0x10;
        }
        for (ii = 0; ii < 4; ii++) {
            obj_id = pCtmObj->fender_obj_id[detPartsSel][ii];
            obj[obj_id].flag &= equ;
        }
        break;
    case kCHOPED_ROOF:
        obj_id = pCtmObj->choped_ref[(detPartsSel + 1) & 1][1];
        if (!(obj[obj_id].flag & 0x10)) {
            obj[obj_id].flag |= 0x10;
            obj_id = pCtmObj->choped_ref[detPartsSel][1];
            obj[obj_id].flag &= equ;
        }
        for (ii = 0; ii < 3; ii++) {
            obj_id = pCtmObj->choped_obj_id[(detPartsSel + 1) & 1][ii];
            obj[obj_id].flag |= 0x10;
            obj_id = pCtmObj->choped_obj_id[detPartsSel][ii];
            obj[obj_id].flag &= equ;
        }
        break;
    case kACCESSARY:
        for (ii = 0; ii < 25; ii++) {
            obj_id = pCtmObj->mole_obj_id[ii];
            obj[obj_id].tex1_id = pCtmObj->mole_tex_id[detPartsSel];
        }
        break;
    case kCONTINENTAL_KID:
        for (ii = 0; ii < 5; ii++) {
            obj_id = pCtmObj->cnt_kid_obj_id[ii];
            obj[obj_id].flag &= equ;
            obj_id = pCtmObj->cntkidShadowObj[ii];
            ptSG->tScnf.data[obj_id].flag |= 0x0400;
        }
        break;
    case kSUSPENSION:
        break;
    case kANTENNA:
        for (ii = 0; ii < 4; ii++) {
            obj_id = pCtmObj->antena_obj_id[detPartsSel][ii];
            obj[obj_id].flag &= equ;
            obj[obj_id].tex1_id = pCtmObj->antena_tex_id[detPartsSel];
        }
        break;
    case kPERFORMANCE_F:
        break;
    case kPERFORMANCE_R:
        break;
    }
    CustomParts_indication(ptSG, partsSel, detPartsSel, car_type);
    SG_makeTexSortIdx(ptSG);
}

/*
================
CustomParts_indication

What some of the cars show or hide besides: a cover over more than one battery, and the like
================
*/
void CustomParts_indication(StSG *ptSG, int partsSel, int detPartsSel, int car_type)
{
    StObj3D *obj;

    obj = ptSG->obj;
    if (car_type == GT_CONTENTS_CAR_IMP61) {
        if (partsSel == kBATTERY && detPartsSel >= 2) {
            obj[96].flag &= ~0x10;
        }
    } else if (car_type == GT_CONTENTS_CAR_IMP63) {
        if (partsSel == kBATTERY && detPartsSel >= 2) {
            obj[89].flag &= ~0x10;
        }
    } else if (car_type == GT_CONTENTS_CAR_IMP64) {
        if (partsSel == kBATTERY && detPartsSel >= 2) {
            obj[92].flag &= ~0x10;
        }
        if (partsSel == kHYDRAULICS && detPartsSel >= 1) {
            obj[95].flag &= ~0x10;
        }
    } else if (car_type == GT_CONTENTS_CAR_MIMP59) {
        if (partsSel == kCONTINENTAL_KID) {
            obj[152].flag |= 0x10;
        }
    }
}

/*
================
NormalParts_nonIndication

The opposite of CustomParts_indication(), for a part that is taken off
================
*/
void NormalParts_nonIndication(StSG *ptSG, int parts_nb, int car_type)
{
    StObj3D *obj;

    obj = ptSG->obj;
    if (car_type == GT_CONTENTS_CAR_IMP61 && parts_nb == kBATTERY) {
        obj[96].flag |= 0x10;
    }
    if (car_type == GT_CONTENTS_CAR_IMP63 && parts_nb == kBATTERY) {
        obj[89].flag |= 0x10;
    }
    if (car_type == GT_CONTENTS_CAR_IMP64 && parts_nb == kBATTERY) {
        obj[92].flag |= 0x10;
    }
    if (car_type == GT_CONTENTS_CAR_MIMP59 && parts_nb == kCONTINENTAL_KID) {
        obj[152].flag &= ~0x10;
    }
}

/*
================
resetCustomObjParts

Takes a part off
================
*/
void resetCustomObjParts(StSG *ptSG, int parts, int car_type)
{
    int ii;
    int jj;
    int obj_id;
    StObj3D *obj;
    StCustomObj *pCtmObj;

    pCtmObj = ptCustomObj[car_type];
    obj = ptSG->obj;
    switch (parts) {
    case kHYDRAULICS:
        for (ii = 0; ii < 3; ii++) {
            obj_id = pCtmObj->hydr_obj_id[ii];
            obj[obj_id].tex1_id = pCtmObj->hydr_tex_id[0];
        }
        for (ii = 3; ii < 9; ii++) {
            obj_id = pCtmObj->hydr_obj_id[ii];
            obj[obj_id].flag |= 0x10;
            obj[obj_id].tex1_id = pCtmObj->hydr_tex_id[0];
        }
        break;
    case kBATTERY:
        for (ii = 1; ii < 8; ii++) {
            obj_id = pCtmObj->battery_obj_id[ii];
            obj[obj_id].flag |= 0x10;
        }
        break;
    case kENGIN:
        break;
    case kWHELL:
        break;
    case kFRONT_CUSTOM:
        break;
    case kREAR_CUSTOM:
        break;
    case kFRONT_PAINT:
        for (ii = 0; ii < pCtmObj->front_obj_num; ii++) {
            obj_id = pCtmObj->front_obj_id[ii];
            obj[obj_id].flag |= 0x10;
        }
        break;
    case kSIDE_PAINT:
        for (ii = 0; ii < pCtmObj->side_obj_num; ii++) {
            obj_id = pCtmObj->sidePnt_obj[ii];
            obj[obj_id].flag |= 0x10;
        }
        break;
    case kREAR_PAINT:
        for (ii = 0; ii < pCtmObj->rear_obj_num; ii++) {
            obj_id = pCtmObj->rear_obj_id[ii];
            obj[obj_id].flag |= 0x10;
        }
        break;
    case kBODY_COLOR:
        Car_refrection(ptSG, 0, car_type);
        break;
    case kFENDER_SKIRT:
        for (ii = 1; ii < 3; ii++) {
            for (jj = 0; jj < 4; jj++) {
                obj_id = pCtmObj->fender_obj_id[ii][jj];
                obj[obj_id].flag |= 0x10;
            }
        }
        for (ii = 1; ii < 2; ii++) {
            obj_id = pCtmObj->fender_ref[ii][1];
            obj[obj_id].flag |= 0x10;
            obj_id = pCtmObj->fender_ref[ii][2];
            obj[obj_id].flag |= 0x10;
        }
        break;
    case kCHOPED_ROOF:
        obj_id = pCtmObj->choped_ref[1][1];
        if (!(obj[obj_id].flag & 0x10)) {
            obj[obj_id].flag |= 0x10;
            obj_id = pCtmObj->choped_ref[0][1];
            obj[obj_id].flag &= ~0x10;
        }
        for (ii = 0; ii < 3; ii++) {
            obj_id = pCtmObj->choped_obj_id[0][ii];
            obj[obj_id].flag &= ~0x10;
            obj_id = pCtmObj->choped_obj_id[1][ii];
            obj[obj_id].flag |= 0x10;
        }
        break;
    case kACCESSARY:
        for (ii = 0; ii < 25; ii++) {
            obj_id = pCtmObj->mole_obj_id[ii];
            obj[obj_id].tex1_id = pCtmObj->mole_tex_id[0];
        }
        break;
    case kCONTINENTAL_KID:
        for (jj = 0; jj < 5; jj++) {
            obj_id = pCtmObj->cnt_kid_obj_id[jj];
            obj[obj_id].flag |= 0x10;
            obj_id = pCtmObj->cntkidShadowObj[jj];
            ptSG->tScnf.data[obj_id].flag &= ~0x0400;
        }
        break;
    case kSUSPENSION:
        break;
    case kANTENNA:
        for (ii = 1; ii < 7; ii++) {
            for (jj = 0; jj < 4; jj++) {
                obj_id = pCtmObj->antena_obj_id[ii][jj];
                obj[obj_id].flag |= 0x10;
                obj[obj_id].tex1_id = pCtmObj->antena_tex_id[0];
            }
        }
        break;
    case kPERFORMANCE_F:
        break;
    case kPERFORMANCE_R:
        break;
    }
    NormalParts_nonIndication(ptSG, parts, car_type);
}

/*
================
ReleasePerformaceParts

Takes the special parts off the player's car, for the front, the rear or both, when the argument is 0
================
*/
void ReleasePerformaceParts(int isFfront_etc, int isRear_etc)
{
    if (isFfront_etc == 0) {
        tTitleSaveGame.tune_status.etc_front = 0;
    }
    if (isRear_etc == 0) {
        tTitleSaveGame.tune_status.etc_rear = 0;
    }
}

/*
================
CarsCondition1P_init

Makes the first player's car a StCAROBJ, with its springs and wheels, on the ground in the middle
================
*/
void CarsCondition1P_init(StSG *ptSG_Car)
{
    float offset;    // our name

    reset_carobj();
    memset(&tCarCon_1P, 0, sizeof(tCarCon_1P));
    SetFlagOfCarobj(&tCarCon_1P, 0);
    SetSgOfCarobj(&tCarCon_1P, ptSG_Car);
    SetParameterTableOfCarobj(&tCarCon_1P, GetCarParTable(TableInterface_CarID(0)));
    offset = GetCenterOffsetOfCarpar(GetCarParTable(TableInterface_CarID(0)));
    init_carobj(&tCarCon_1P, 0.0f, -offset, 0.0f);
    SetCarModelParameter(&tCarCon_1P);
}

/*
================
CarsCondition2P_init

The same for the second player's car
================
*/
void CarsCondition2P_init(StSG *ptSG_Car)
{
    float offset;    // our name

    reset_carobj();
    memset(&tCarCon_2P, 0, sizeof(tCarCon_2P));
    SetFlagOfCarobj(&tCarCon_2P, 0);
    SetSgOfCarobj(&tCarCon_2P, ptSG_Car);
    SetParameterTableOfCarobj(&tCarCon_2P, GetCarParTable(TableInterface_CarID(1)));
    offset = GetCenterOffsetOfCarpar(GetCarParTable(TableInterface_CarID(1)));
    init_carobj(&tCarCon_2P, 0.0f, -offset, 0.0f);
    SetCarModelParameter(&tCarCon_2P);
}

/*
================
CarsCondition1P_setPos

The first player's car at (xx, zz), turned by `rot` degrees
================
*/
void CarsCondition1P_setPos(int xx, int zz, int rot)
{
    reset_carobj();
    memset(&tCarCon_1P, 0, sizeof(tCarCon_1P));
    SetFlagOfCarobj(&tCarCon_1P, 0);
    SetSgOfCarobj(&tCarCon_1P, &tSG_Car);
    SetParameterTableOfCarobj(&tCarCon_1P, GetCarParTable(TableInterface_CarID(0)));
    init_carobj(&tCarCon_1P, xx, zz, (float) rot * M_PI / 180.0);
}

/*
================
CarsCondition2P_setPos

The second player's car at (xx, zz), turned by `rot` degrees
================
*/
void CarsCondition2P_setPos(int xx, int zz, int rot)
{
    init_carobj(&tCarCon_2P, xx, zz, (float) rot * M_PI / 180.0);
    SetCarModelParameter(&tCarCon_2P);
}

/*
================
CarsCondition1P_ex

One frame of the first player's car
================
*/
void CarsCondition1P_ex(void)
{
    SetCarModelParameter(&tCarCon_1P);
    ex_carobj(&tCarCon_1P);
}

/*
================
CarsCondition2P_ex

One frame of the second player's car
================
*/
void CarsCondition2P_ex(void)
{
    ex_carobj(&tCarCon_2P);
    SetCarModelParameter(&tCarCon_2P);
}

/*
================
susCondition_Change

Nothing in the game calls it
================
*/
void susCondition_Change(void)
{
    TuningCarobj(&tCarCon_1P);
    ChangeCarobj_UnlimitedParameter(&tCarCon_1P);
}

/*
================
Car1_ObjCreate

Makes a car from its files, with its parts, its shadow and its springs
================
*/
void Car1_ObjCreate(StNbReadSgFile *pNbSG, StSG *ptSG, int pic_group, StGameTitle_TuneStatus *ptCustom)
{
    int car_type;    // our name

    nbReadSg_create(pNbSG, ptSG, pic_group);
    car_type = GameTable_GetCarCDImageToID(pNbSG->bin_id);
    setCustomCar(ptSG, ptCustom, car_type);
    SG_createShadowmap(ptSG, 1);
    CarsCondition1P_init(ptSG);
    PlayerSgLoadEndSet(0);
}
