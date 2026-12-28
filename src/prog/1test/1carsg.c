// 1carsg.c -- moves the parts of a car's model: body, wheels, lower arms, rear axle with its shaft and arms, springs and dampers
//
// The parts are found by their number (object_type in the scene): 10 rear axle, 18 where the shaft leaves the engine, 19 body, 21 the shaft's end at
// the axle. The numbers of the other parts are in the tables, where the wheels stand in the usual order: front right, front left, rear right, rear
// left. A model has centimetres, and it looks the other way: Image2Model turns by 180 degrees and scales by 100.

#include "common.h"

static void *FindObjectOfObjectType(StSG *SG, int Type);
static void GetPartsObjectAddress(StCAROBJ *Car);
static void GetImage2ModelMatrix(StCAROBJ *Car);
static void GetLocalPositionOfObject1(float *Pos, StObj3D *Obj);
static void GetLocalPositionOfObject2(float *Pos, StObj3D *OYA, StObj3D *Obj);
static void GetLocalSiseiOfObject(float *Qrt, StObj3D *Obj);
static void SetAverageTireRadius(StCARMODEL *MODEL);
static void AdjustTireInfo(StCARMODEL *MODEL);
static void GetTireINFO(StCAROBJ *Car);
static void GetTralingarmINFO(StCAROBJ *Car);
static void GetEngineShaftINFO(StCAROBJ *Car);
static void GetBodyBanePosition(StCAROBJ *Car);
static void GetBaseModelINFO(StCAROBJ *Car);
static void SetupBodyModel(StCAROBJ *Car);
static void RotationTireModel(StCAROBJ *Car);
static void SetupLowerarmModel(StCAROBJ *Car);
static void GetRigidaxleINFO(StCAROBJ *Car);
static void SetupRigidaxleModel(StCAROBJ *Car);
static void SetupTralingarmModel(StCAROBJ *Car);
static void GetTarmSusINFO(StCAROBJ *Car);
static void SetupRearDamperSisei(StCAROBJ *Car);
static int ON_Larm[] = { 3, 0 };                // the lower arms of the front wheels
static int ON_Tarm1[] = { 8, 6 };               // the arms that hold the rear axle, where they are fixed to the body
static int ON_Tarm2[] = { 9, 7 };               // the same arms, the ends at the axle
static int ON_Bane[] = { 23, 22, 17, 16 };      // the springs
static int ON_Damper[] = { 25, 24, 15, 14 };    // the dampers
static int ON_TIRE[] = { 5, 2, 12, 11 };        // the wheels

/*
================
FindObjectOfObjectType

Returns NULL when the scene has no part with the number
================
*/
static void *FindObjectOfObjectType(StSG *SG, int Type)
{
    StScn *scn = SG->tScnf.data;
    StObj3D *obj = SG->obj;
    int max = SG->num_obj;
    int ii;

    for (ii = 0; ii < max; ii++) {
        if (scn[ii].object_type == Type) {
            return &obj[ii];
        }
    }
    return NULL;
}

/*
================
GetPartsObjectAddress

Finds the 26 parts
================
*/
static void GetPartsObjectAddress(StCAROBJ *Car)
{
    StSG *sg;
    int ii;

    sg = Car->MODEL.SG;
    for (ii = 0; ii < 26; ii++) {
        Car->MODEL.PartsOBJ[ii] = FindObjectOfObjectType(sg, ii);
    }
}

/*
================
GetImage2ModelMatrix
================
*/
static void GetImage2ModelMatrix(StCAROBJ *Car)
{
    sceVu0FMATRIX mat;

    sceVu0CopyMatrix(mat, MATRIX_UNIT);
    mat[0][0] = mat[1][1] = mat[2][2] = 100.0f;
    sceVu0RotMatrixY(Car->MODEL.Image2Model, mat, M_PI);
}

/*
================
GetLocalPositionOfObject1

The place of a part, seen from the topmost part above it
================
*/
static void GetLocalPositionOfObject1(float *Pos, StObj3D *Obj)
{
    sceVu0FVECTOR pos;

    sceVu0CopyVector(pos, &Obj->pos.x);
    Obj = Obj->oya_obj;
    while (Obj->oya_obj) {
        ApplyQuaternion(pos, &Obj->qrot.x, pos);
        sceVu0MulVector(pos, pos, &Obj->scale.x);
        sceVu0AddVector(pos, pos, &Obj->pos.x);
        pos[3] = 0.0f;
        Obj = Obj->oya_obj;
    }
    sceVu0CopyVectorXYZ(Pos, pos);
}

/*
================
GetLocalPositionOfObject2

The place of a part, seen from the part OYA above it
================
*/
static void GetLocalPositionOfObject2(float *Pos, StObj3D *OYA, StObj3D *Obj)
{
    sceVu0FVECTOR pos;

    sceVu0CopyVector(pos, VECTOR_ZERO);
    while (Obj != OYA) {
        pos[3] = 0.0f;
        sceVu0AddVector(pos, pos, &Obj->pos.x);
        Obj = Obj->oya_obj;
        if (Obj) {
            ApplyQuaternion(pos, &Obj->qrot.x, pos);
            sceVu0MulVector(pos, pos, &Obj->scale.x);
        }
    }
    sceVu0CopyVectorXYZ(Pos, pos);
}

/*
================
GetLocalSiseiOfObject

The rotation of a part, seen from the topmost part above it
================
*/
static void GetLocalSiseiOfObject(float *Qrt, StObj3D *Obj)
{
    sceVu0FVECTOR qrt;

    sceVu0CopyVector(qrt, &Obj->qrot.x);
    Obj = Obj->oya_obj;
    while (Obj) {
        if (Obj->oya_obj) {
            MultQuaternion(qrt, &Obj->qrot.x, qrt);
        }
        Obj = Obj->oya_obj;
    }
    NormalizeQuaternion(Qrt, qrt);
}

/*
================
SetAverageTireRadius

Gives all four tyres the average of their radii
================
*/
static void SetAverageTireRadius(StCARMODEL *MODEL)
{
    float rr = 0.0f;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        rr += MODEL->TireRadius[ii];
    }
    for (ii = 0; ii < 4; ii++) {
        MODEL->TireRadius[ii] = rr * 0.25;
    }
}

/*
================
AdjustTireInfo

Makes the tyres equal, and the two sides of the rear axle
================
*/
static void AdjustTireInfo(StCARMODEL *MODEL)
{
    float off = (MODEL->TireBottom2DeffOFF[0] + MODEL->TireBottom2DeffOFF[1]) * 0.5;    // our name

    MODEL->TireBottom2DeffOFF[0] = MODEL->TireBottom2DeffOFF[1] = off;
    SetAverageTireRadius(MODEL);
}

/*
================
GetTireINFO

Measures the tyres: their radius, in metres, and where the lower arm or the axle lies, seen from the lower end of the spring
================
*/
static void GetTireINFO(StCAROBJ *Car)
{
    StCARMODEL *model = &Car->MODEL;
    StObj3D **obj = (StObj3D **) Car->MODEL.PartsOBJ;
    StCARPAR *par = Car->PAR;
    StMODELPAR *mod = par->MODEL;    // our name
    int ii;

    for (ii = 0; ii < 4; ii++) {
        model->TireRadius[ii] = obj[ON_TIRE[ii]]->clip_max_r * 0.01;
        if (ii < 2) {
            sceVu0FVECTOR pos;    // our name
            sceVu0FVECTOR mnt;    // our name
            sceVu0FVECTOR tir;    // our name
            sceVu0FVECTOR off;    // our name

            sceVu0ScaleVector(mnt, mod->MountOff[ii], 100.0f);
            GetLocalPositionOfObject1(pos, obj[ON_Damper[ii]]);
            GetLocalPositionOfObject2(tir, obj[ON_Larm[ii]], obj[ON_TIRE[ii]]);
            sceVu0SubVector(off, mnt, pos);
            sceVu0SubVector(off, off, tir);
            sceVu0CopyVector(model->TireBottom2LarmOFF[ii], off);
        } else {
            model->TireBottom2DeffOFF[ii - 2] = -obj[ON_TIRE[ii]]->pos.y;
        }
    }
    AdjustTireInfo(model);
}

/*
================
GetTralingarmINFO

Measures the two arms that hold the rear axle: where they are fixed to the body and to the axle
================
*/
static void GetTralingarmINFO(StCAROBJ *Car)
{
    StCARMODEL *mod = &Car->MODEL;    // our name
    StObj3D **obj = (StObj3D **) Car->MODEL.PartsOBJ;
    int ii;

    for (ii = 0; ii < 2; ii++) {
        StObj3D *arm2 = obj[ON_Tarm2[ii]];    // our name

        GetLocalPositionOfObject1(mod->TarmOfBodyPOS[ii], obj[ON_Tarm1[ii]]);

        mod->Tarm1OfRaxleOFF[ii][0] = mod->TarmOfBodyPOS[ii][0];
        mod->Tarm1OfRaxleOFF[ii][1] = -arm2->pos.y;
        mod->Tarm1OfRaxleOFF[ii][2] = 0.0f;

        mod->Tarm2OfRaxleOFF[ii][0] = mod->TarmOfBodyPOS[ii][0] + arm2->pos.x;
        mod->Tarm2OfRaxleOFF[ii][1] = arm2->pos.y;
        mod->Tarm2OfRaxleOFF[ii][2] = 0.0f;

        mod->TarmBaseNOR[ii][0] = arm2->pos.x;
        mod->TarmBaseNOR[ii][1] = arm2->pos.y;
    }
}

/*
================
GetEngineShaftINFO

Where the shaft leaves the engine
================
*/
static void GetEngineShaftINFO(StCAROBJ *Car)
{
    StObj3D *obj = Car->MODEL.PartsOBJ[18];    // our name

    GetLocalPositionOfObject1(Car->MODEL.ShaftEndOfBodyPOS, obj);
}

/*
================
GetBodyBanePosition

Where the upper ends of the springs are
================
*/
static void GetBodyBanePosition(StCAROBJ *Car)
{
    StObj3D **obj = (StObj3D **) Car->MODEL.PartsOBJ;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        GetLocalPositionOfObject1(Car->MODEL.SusOfBodyPOS[ii], obj[ON_Bane[ii]]);
    }
}

/*
================
GetBaseModelINFO

Place and direction of the model
================
*/
static void GetBaseModelINFO(StCAROBJ *Car)
{
    StCARMODEL *model = &Car->MODEL;

    MultQuaternion(model->Quaternion, Car->BODY.Quaternion, Y180_QUATERNION);
    Quaternion2Matrix(model->Matrix, model->Quaternion);
    sceVu0ScaleVector(model->Position, Car->POS.ModelPosition, 100.0f);
}

/*
================
SetupBodyModel

Moves the body
================
*/
static void SetupBodyModel(StCAROBJ *Car)
{
    StCARMODEL *mod = &Car->MODEL;
    StObj3D *obj = mod->PartsOBJ[19];

    sceVu0CopyVector(&obj->qrot.x, mod->Quaternion);
    sceVu0CopyVectorXYZ(&obj->pos.x, mod->Position);
}

/*
================
RotationTireModel

Turns the wheels, and the front ones also with the steering
================
*/
static void RotationTireModel(StCAROBJ *Car)
{
    sceVu0FVECTOR *han = &Car->HAND.DispQuaternion;
    StObj3D **obj = (StObj3D **) Car->MODEL.PartsOBJ;
    int ii;

    for (ii = 0; ii < 4; ii++) {
        sceVu0FVECTOR qrt;

        RadianXYZ2Quaternion(qrt, Car->TIRE[ii].Rotate, 0.0f, 0.0f);
        if (ii < 2) {
            MultQuaternion(qrt, *han, qrt);
        }
        NormalizeQuaternion(&obj[ON_TIRE[ii]]->qrot.x, qrt);
    }
}

/*
================
SetupLowerarmModel

Moves the front lower arms up and down with their springs
================
*/
static void SetupLowerarmModel(StCAROBJ *Car)
{
    StObj3D **obj = (StObj3D **) Car->MODEL.PartsOBJ;
    int ii;

    for (ii = 0; ii < 2; ii++) {
        StCARSUS *sus = &Car->SUS[ii];                           // our name
        sceVu0FVECTOR vec = { 0.0f, sus->MountToTireLenLIM };    // our name

        sceVu0ApplyMatrix(vec, sus->LocalMatrix, vec);
        sceVu0ApplyMatrix(vec, Car->MODEL.Image2Model, vec);
        sceVu0AddVector(vec, vec, Car->MODEL.TireBottom2LarmOFF[ii]);
        obj[ON_Larm[ii]]->pos.y = vec[1];
    }
}

/*
================
GetRigidaxleINFO

Place and direction of the rear axle, which connects the two rear wheels: it lies halfway between them, points at the engine and leans with the wheels
================
*/
static void GetRigidaxleINFO(StCAROBJ *Car)
{
    StCARMODEL *mod = &Car->MODEL;
    StMODELPAR *tbl = mod->TBL;
    sceVu0FVECTOR tire[2];
    int ii;

    for (ii = 0; ii < 2; ii++) {
        StCARSUS *sus = &Car->SUS[ii + 2];                       // our name
        sceVu0FVECTOR vec = { 0.0f, sus->MountToTireLenLIM };    // our name

        sceVu0ApplyMatrix(vec, sus->LocalMatrix, vec);
        sceVu0AddVector(vec, tbl->MountOff[ii + 2], vec);
        sceVu0ApplyMatrix(tire[ii], mod->Image2Model, vec);
        tire[ii][1] += mod->TireBottom2DeffOFF[ii];
    }

    {
        sceVu0FVECTOR vec;    // our name

        sceVu0AddVector(vec, tire[0], tire[1]);
        sceVu0ScaleVector(mod->RaxlePOS, vec, 0.5f);
    }

    {
        sceVu0FVECTOR roll;
        sceVu0FVECTOR pitch;
        sceVu0FVECTOR trg;
        sceVu0FVECTOR nor;

        sceVu0SubVector(trg, mod->RaxlePOS, mod->ShaftEndOfBodyPOS);
        mod->ShaftLength = GetVectorLength(trg);
        sceVu0CopyVector(nor, trg);
        nor[1] = 0.0f;
        sceVu0Normalize(trg, trg);
        sceVu0Normalize(nor, nor);
        VectorArc2Quaternion(pitch, nor, trg);

        sceVu0SubVector(trg, tire[0], tire[1]);
        sceVu0CopyVector(nor, trg);
        nor[1] = 0.0f;
        sceVu0Normalize(trg, trg);
        sceVu0Normalize(nor, nor);
        VectorArc2Quaternion(roll, nor, trg);

        MultQuaternion(mod->RaxleQRT, pitch, roll);
    }
}

/*
================
SetupRigidaxleModel

Moves the rear axle and makes the shaft reach it
================
*/
static void SetupRigidaxleModel(StCAROBJ *Car)
{
    StCARMODEL *mod = &Car->MODEL;
    StObj3D **obj = (StObj3D **) Car->MODEL.PartsOBJ;
    StObj3D *deff = obj[10];

    {
        sceVu0FVECTOR pos;    // our name

        sceVu0ApplyMatrix(pos, mod->Matrix, mod->RaxlePOS);
        sceVu0AddVector(pos, pos, mod->Position);
        sceVu0CopyVectorXYZ(&deff->pos.x, pos);
    }
    MultQuaternionNor(&deff->qrot.x, mod->Quaternion, mod->RaxleQRT);
    obj[21]->pos.z = -mod->ShaftLength;
}

/*
================
SetupTralingarmModel

Turns the two arms of the rear axle so that they reach it, and makes them as long as needed
================
*/
static void SetupTralingarmModel(StCAROBJ *Car)
{
    StCARMODEL *mod = &Car->MODEL;    // our name
    StObj3D **obj = (StObj3D **) Car->MODEL.PartsOBJ;
    sceVu0FVECTOR *qrt = &Car->MODEL.RaxleQRT;
    sceVu0FVECTOR *pos = &Car->MODEL.RaxlePOS;
    int ii;

    for (ii = 0; ii < 2; ii++) {
        sceVu0FVECTOR vec;    // our name
        sceVu0FVECTOR trg;    // our name
        sceVu0FVECTOR now;    // our name

        ApplyQuaternion(vec, *qrt, mod->Tarm1OfRaxleOFF[ii]);
        sceVu0AddVector(vec, vec, *pos);
        sceVu0SubVector(vec, vec, mod->TarmOfBodyPOS[ii]);
        mod->TarmBaseNOR[ii][2] = GetVectorLength(vec);

        ApplyQuaternion(vec, *qrt, mod->Tarm2OfRaxleOFF[ii]);
        sceVu0AddVector(vec, vec, *pos);
        sceVu0SubVector(vec, vec, mod->TarmOfBodyPOS[ii]);
        sceVu0Normalize(now, mod->TarmBaseNOR[ii]);
        sceVu0Normalize(trg, vec);
        VectorArc2Quaternion(&obj[ON_Tarm1[ii]]->qrot.x, now, trg);
        obj[ON_Tarm2[ii]]->pos.z = mod->TarmBaseNOR[ii][2];
    }
}

/*
================
GetTarmSusINFO

Length and direction of the rear springs, which stand on the arms of the axle
================
*/
static void GetTarmSusINFO(StCAROBJ *Car)
{
    StCARMODEL *mod = &Car->MODEL;    // our name
    StObj3D **obj = (StObj3D **) Car->MODEL.PartsOBJ;
    int ii;

    for (ii = 0; ii < 2; ii++) {
        sceVu0FVECTOR vec;    // our name
        int id = ii + 2;      // our name

        GetLocalPositionOfObject1(mod->SusOfTarmPOS[ii], obj[ON_Damper[id]]);
        sceVu0SubVector(vec, mod->SusOfBodyPOS[id], mod->SusOfTarmPOS[ii]);
        sceVu0Normalize(mod->SusOfTarmNOR[ii], vec);
        mod->SuspentionLength[id] = GetVectorLength(vec);
    }
}

/*
================
SetupRearDamperSisei

Turns and stretches the rear springs and dampers. In the model they are 40 cm long.
================
*/
static void SetupRearDamperSisei(StCAROBJ *Car)
{
    StObj3D **obj = (StObj3D **) Car->MODEL.PartsOBJ;
    int ii;

    for (ii = 0; ii < 2; ii++) {
        sceVu0FVECTOR qrt;                                      // our name
        sceVu0FVECTOR nor;                                      // our name
        int id = ii + 2;                                        // our name
        float scl = Car->MODEL.SuspentionLength[id] / 40.0f;    // our name
        StObj3D *prt = obj[ON_Damper[id]];                      // our name

        GetLocalSiseiOfObject(qrt, prt->oya_obj);
        ApplyQuaternion(nor, qrt, VECTOR_MY_NOR);
        sceVu0Normalize(nor, nor);
        VectorArc2Quaternion(&prt->qrot.x, nor, Car->MODEL.SusOfTarmNOR[ii]);
        prt->scale.y = scl;

        prt = obj[ON_Bane[id]];
        VectorArc2Quaternion(&prt->qrot.x, VECTOR_MY_NOR, Car->MODEL.SusOfTarmNOR[ii]);
        prt->scale.y = scl;
    }
}

/*
================
SetCarModelParameter

Moves all parts of the model to where the car is now
================
*/
void SetCarModelParameter(void *Car)
{
    GetBaseModelINFO(Car);
    SetupBodyModel(Car);
    RotationTireModel(Car);
    SetupLowerarmModel(Car);
    GetRigidaxleINFO(Car);
    SetupRigidaxleModel(Car);
    SetupTralingarmModel(Car);
    GetTarmSusINFO(Car);
    SetupRearDamperSisei(Car);
}

/*
================
InitCarobjModel

Finds the parts of a new model and measures them
================
*/
void InitCarobjModel(void *Car)
{
    GetPartsObjectAddress(Car);
    GetImage2ModelMatrix(Car);
    GetTireINFO(Car);
    GetTralingarmINFO(Car);
    GetBodyBanePosition(Car);
    GetEngineShaftINFO(Car);
}
