// 1gallery.c -- the people at the edge of the street: groups of them appear when the car comes near, judge its tricks, cheer or grumble, and become
// fans. Flag of a person: 0x01 a fan, 0x02 was one before the battle, 0x04 has become one in it, 0x08 just now, 0x10 has just given points, 0x20 has
// seen the trick that he likes, 0x40 has given points at all.

#include "common.h"

static int FanFlag2ObjFlag(int Flag);
static int GetFanRateOfBlock(StGalBLOCK *Block);
static void GetHeartGalOBJ(StGalOBJ *OBJ);
static void SetFukidashi(StGalOBJ *OBJ, float OffZ, int Type, int Time);
static void SetDedashiFukidashi(StGalOBJ *OBJ, float OffZ, int Type, int Time);
static int GetGoodFukidashiNum(void);
static int GetBadFukidashiNum(void);
static int DedashiFukidashiGalOBJ(StGalOBJ *OBJ, int Same);
static int IsNextShape(StGalOBJ *OBJ);
static int IsPatternEnd(StGalOBJ *OBJ);
static void NextPattern(StGalOBJ *OBJ);
static int AnimationGalOBJ(StGalOBJ *OBJ);
static void AnimationGalBLOCK(StGalBLOCK *BLOCK);
static void AnimationGallery(void);
static void RequestAnimationGalOBJ(StGalOBJ *OBJ, int Type);
static void InitialAnimationOBJ(StGalOBJ *OBJ, int Pattern);
static void *CreateGalOBJ3D(StGalOBJ *OBJ, int Pattern);
static void DestroyGalOBJ3D(StGalOBJ *OBJ);
static void CreateGalOBJ(StGalOBJ *OBJ, StFAN *Fan, StSTROBJ *Table, float *Pos);
static void DestroyGalOBJ(StGalOBJ *OBJ);
static void DestroyNGalOBJ(StGalOBJ *OBJ, int Nobj);
static void MakeRandN(int Max);
static int GetRandN(int NN);
static void *OpenGalOBJ(StFAN *Fan, StSTROBJ **Table, float PosX, int Nobj);
static void CloseGalOBJ(StGalOBJ *OBJ, int Nobj);
static void *CreateGalBLOCK(StGalBLOCK *Block, StSTRCP *Table, StFAN *Fan);
static void DestroyGalBLOCK(StGalBLOCK *Block);
static void *OpenGalBLOCK(StSTRCP *Table, StFAN *Fan, int Nblock);
static void CloseGalBLOCK(StGalBLOCK *Block, int Nblock);
static void OpenGallery(StSTRCP *Table, StAREAFAN *FanWork, int Training);
static void CloseGallery(void);
static void DrawGalOBJ(StGalOBJ *OBJ);
static void DrawGalBLOCK(StGalBLOCK *Block);
static void DrawGallery(void);
static void OnScreenOfGalBLOCK(StGalBLOCK *BLOCK);
static void OutScreenOfGalBLOCK(StGalBLOCK *BLOCK);
static void DestroyGalBlocObj(StGalBLOCK *BLOCK);
static void ExGalBLOCK(StGalBLOCK *Block, float PosX);
static void ExJudgeGallery(float PosX);
static void ExGallery(float PosX);
static void CheckScoreUpGalOBJ(StGalOBJ *OBJ, int Score);
static void ReactionGalOBJ(StGalOBJ *OBJ);
static void ExLastJudgeGalOBJ(StGalOBJ *OBJ);
static int GetGroupWazaBit(int WazaBit);
static char *GetGroupName(int WazaBit);
static void ExJudgeGalOBJ(StGalOBJ *OBJ);
static void DedashiFukidashiGalBLOCK(StGalBLOCK *Block);
static void ExJudgeGalBLOCK(StGalBLOCK *Block);
static void ExLastJudgeGalBLOCK(StGalBLOCK *Block);
static void JudgeGalBLOCK(StGalBLOCK *Block);
static int ObjFlag2FanFlag(int Flag);
static void GalleryWork2FanWork(void);
static void SaishuuHanteiGallery(void);
static void InitCirclePosition(float DisableAngle, float ScaleX, float ScaleZ);
static void GetNextCirclePosition(float *POS);
static void SetEnddemoGallery(float PosX, float PosZ, int Ngallery);
static void AllOutScreenGallery(void);
static void EntryEnddemoGallery(float PosX, float PosZ, int Ngallery);
static StSHAPE ANM_NOR[] = {
    { 0, 16 },
    { 3, 16 }
};
static StSHAPE ANM_GOOD[] = {
    { 0, 16 },
    { 1, 16 },
    { 3, 16 },
    { 1, 16 }
};
static StSHAPE ANM_BAD[] = {
    { 0, 16 },
    { 2, 16 },
    { 3, 16 },
    { 2, 16 }
};
static StANIMTBL ANM_TBL[] = {
    { 2, ANM_NOR },
    { 4, ANM_GOOD },
    { 4, ANM_BAD }
};
static StGALLERY GalInfo;
static int RandN[20];
static struct {
    float Angle;                                    // 0x0
    float DisableAngle;                             // 0x4
    float ScaleX;                                   // 0x8
    float ScaleZ;                                   // 0xC
} CircleWK;

/*
================
FanFlag2ObjFlag

Turns a saved flag into a person's flag
================
*/
static int FanFlag2ObjFlag(int Flag)
{
    int ret = 0;    // our name

    if (Flag & 0x1) {
        ret = 0x2 | 0x1;
    }
    return ret;
}

/*
================
GetFanRateOfBlock

Returns how many percent of a group are fans
================
*/
static int GetFanRateOfBlock(StGalBLOCK *Block)
{
    StGalOBJ *obj;
    int max;
    int ff;
    int ii;

    max = Block->Nobj;
    obj = Block->GOBJ;
    ff = 0;
    for (ii = 0; ii < max; ii++) {
        ff += obj[ii].Flag & 0x1;
    }
    if (max == 0) {
        return 0;
    }
    return ff * 100 / max;
}

/*
================
GetHeartGalOBJ

Lets a heart fly from a new fan to the car
================
*/
static void GetHeartGalOBJ(StGalOBJ *OBJ)
{
    StVector4 vec;

    vec.x = OBJ->POS[0] * 100.0f;
    vec.y = (OBJ->POS[1] - 2.0) * 100.0;
    vec.z = OBJ->POS[2] * 100.0f;
    ReqHeart(StrInfo.Car, &vec);
}

/*
================
SetFukidashi

Shows a bubble over a person's head, after a trick
================
*/
static void SetFukidashi(StGalOBJ *OBJ, float OffZ, int Type, int Time)
{
    float xx = OBJ->POS[0] * 100.0;                            // our name
    float yy = (OBJ->POS[1] - 2.5) * 100.0 - rand() % 50;    // our name
    float zz = (OBJ->POS[2] + OffZ) * 100.0;                   // our name

    RequestFukidashi(Type, Time, xx, yy, zz);
}

/*
================
SetDedashiFukidashi

The same when the car comes near, a little higher
================
*/
static void SetDedashiFukidashi(StGalOBJ *OBJ, float OffZ, int Type, int Time)
{
    float xx = OBJ->POS[0] * 100.0f;
    float yy = (OBJ->POS[1] - 2.6) * 100.0 - rand() % 50;    // our name
    float zz = (OBJ->POS[2] + OffZ) * 100.0;                   // our name

    RequestFukidashi(Type, Time, xx, yy, zz);
}

/*
================
GetGoodFukidashiNum

Returns one of the three pleased bubbles by chance
================
*/
static int GetGoodFukidashiNum(void)
{
    static short TBL[] = { 1, 2, 3 };
    int nn = rand() % (sizeof(TBL) / sizeof(TBL[0]));    // our name

    return TBL[nn];
}

/*
================
GetBadFukidashiNum

Returns one of the two disappointed bubbles by chance
================
*/
static int GetBadFukidashiNum(void)
{
    static short TBL[] = { 0, 4 };
    int nn = rand() % (sizeof(TBL) / sizeof(TBL[0]));    // our name

    return TBL[nn];
}

/*
================
DedashiFukidashiGalOBJ

Shows in a bubble which trick a person wants to see, or that he is a fan already. Same has a bit for each bubble that the group shows by now, so that
none comes twice; the new value is returned.
================
*/
static int DedashiFukidashiGalOBJ(StGalOBJ *OBJ, int Same)
{
    StSTROBJ *obj;
    int bit;

    obj = OBJ->ObjectTable;
    bit = obj->JudgeBit;
    if (OBJ->Flag & 0x2) {
        if (!(Same & 0x20)) {
            Same |= 0x20;
            SetDedashiFukidashi(OBJ, 0.2f, 11, 120);
        }
    } else if (!(bit & ~0x000F0)) {
        if (!(Same & 0x1)) {
            Same |= 0x1;
            SetDedashiFukidashi(OBJ, 0.0f, 5, 120);
        }
    } else if (!(bit & ~0x00F00)) {
        if (!(Same & 0x2)) {
            Same |= 0x2;
            SetDedashiFukidashi(OBJ, 0.0f, 6, 120);
        }
    } else if (!(bit & ~0xF0000)) {
        if (!(Same & 0x4)) {
            Same |= 0x4;
            SetDedashiFukidashi(OBJ, 0.0f, 7, 120);
        }
    } else if (!(bit & ~0x0000F)) {
        if (!(Same & 0x8)) {
            Same |= 0x8;
            SetDedashiFukidashi(OBJ, 0.0f, 8, 120);
        }
    } else if (!(bit & ~0x0F000)) {
        if (!(Same & 0x10)) {
            Same |= 0x10;
            SetDedashiFukidashi(OBJ, 0.0f, 9, 120);
        }
    }
    return Same;
}

/*
================
IsNextShape

Returns whether it is time for the next picture of a person
================
*/
static int IsNextShape(StGalOBJ *OBJ)
{
    if (OBJ->IsShapeChange) {
        OBJ->IsShapeChange = 0;
    } else {
        int time;

        time = ANM_TBL[OBJ->PatternNum].TABLE[OBJ->ShapeNum].TIME;
        if (OBJ->timer > time) {
            OBJ->ShapeNum++;
            OBJ->timer = 0;
            return 1;
        }
    }
    return 0;
}

/*
================
IsPatternEnd

Returns whether a person's movement is over; if not, takes its next picture
================
*/
static int IsPatternEnd(StGalOBJ *OBJ)
{
    StANIMTBL *anim;

    anim = &ANM_TBL[OBJ->PatternNum];
    if (OBJ->ShapeNum >= anim->Nshape) {
        return 1;
    }
    OBJ->AnimNum = anim->TABLE[OBJ->ShapeNum].AnimNum;
    return 0;
}

/*
================
NextPattern

Goes on to the movement that was asked for, or stands
================
*/
static void NextPattern(StGalOBJ *OBJ)
{
    int pat;

    pat = 0;
    if (OBJ->nreq > 0) {
        pat = OBJ->req[OBJ->req_poi & 0x3];
        OBJ->req_poi++;
        OBJ->nreq--;
    }
    OBJ->PatternNum = pat;
    OBJ->ShapeNum = 0;
    OBJ->AnimNum = ANM_TBL[pat].TABLE[0].AnimNum;
}

/*
================
AnimationGalOBJ

Moves a person on. Returns 1 when another picture is to be shown.
================
*/
static int AnimationGalOBJ(StGalOBJ *OBJ)
{
    OBJ->timer++;
    if (IsNextShape(OBJ)) {
        if (IsPatternEnd(OBJ)) {
            NextPattern(OBJ);
        }
        OBJ->IsShapeChange = 1;
        return 1;
    }
    return 0;
}

/*
================
AnimationGalBLOCK

Moves a group on
================
*/
static void AnimationGalBLOCK(StGalBLOCK *BLOCK)
{
    StGalOBJ *obj;
    int max;
    int ii;

    max = BLOCK->Nobj;
    obj = BLOCK->GOBJ;
    for (ii = 0; ii < max; ii++) {
        if (obj[ii].IsCreate) {
            if (AnimationGalOBJ(&obj[ii])) {
                EfxStage_setAA_Obj3D(GalInfo.Stage, &obj[ii].O3D, obj[ii].KindNum, obj[ii].AnimNum);
            }
        }
    }
}

/*
================
AnimationGallery

Moves all groups on that can be seen
================
*/
static void AnimationGallery(void)
{
    StGalBLOCK *block;
    int max;
    int ii;

    block = GalInfo.BLOCK;
    max = GalInfo.Nblock;
    if (!GalInfo.IsTraining) {
        for (ii = 0; ii < max; ii++) {
            if (block[ii].IsOnScreen) {
                AnimationGalBLOCK(&block[ii]);
            }
        }
    }
}

/*
================
RequestAnimationGalOBJ

Asks for a movement: 0 stands, 1 cheers, 2 grumbles. While one is waiting, no other is taken.
================
*/
static void RequestAnimationGalOBJ(StGalOBJ *OBJ, int Type)
{
    if (OBJ->nreq <= 0) {
        int nn = OBJ->req_poi + OBJ->nreq;

        OBJ->req[nn & 0x3] = Type;
        OBJ->nreq++;
    }
}

/*
================
InitialAnimationOBJ

Begins a movement somewhere in its middle, so that not all people do the same
================
*/
static void InitialAnimationOBJ(StGalOBJ *OBJ, int Pattern)
{
    StSHAPE *shape;
    int nn;    // our name

    shape = ANM_TBL[Pattern].TABLE;
    nn = rand() % ANM_TBL[Pattern].Nshape;
    OBJ->PatternNum = Pattern;
    OBJ->ShapeNum = nn;
    OBJ->timer = rand() % shape[nn].TIME;
    OBJ->AnimNum = shape[nn].AnimNum;
    OBJ->IsShapeChange = 1;
    OBJ->nreq = 0;
}

/*
================
CreateGalOBJ3D

Makes the object that is drawn for a person, or for a pylon in the training
================
*/
static void *CreateGalOBJ3D(StGalOBJ *OBJ, int Pattern)
{
    StObj3D *des;
    int kind;

    des = &OBJ->O3D;
    kind = OBJ->KindNum;
    InitialAnimationOBJ(OBJ, Pattern);
    if (GalInfo.IsTraining) {
        StObj3D *src = EfxStage_getAAObj(GalInfo.Stage, 15, 0);    // our name

        Obj3D_copy_create(des, src);
    } else {
        StObj3D *src = EfxStage_getAAObj(GalInfo.Stage, kind, 0);    // our name

        Obj3D_copy_create(des, src);
        EfxStage_setAA_Obj3D(GalInfo.Stage, des, kind, OBJ->AnimNum);
    }
    OBJ->IsCreate = 1;
    des->flag |= 0x40;
    des->pos.x = OBJ->POS[0] * 100.0f;
    des->pos.y = OBJ->POS[1] * 100.0f;
    des->pos.z = OBJ->POS[2] * 100.0f;
    return des;
}

/*
================
DestroyGalOBJ3D

Frees that object
================
*/
static void DestroyGalOBJ3D(StGalOBJ *OBJ)
{
    Obj3D_destroy(&OBJ->O3D);
    OBJ->IsCreate = 0;
}

/*
================
CreateGalOBJ

Prepares a person: which one of 1strtbl.c he is, where he stands, whether he is a fan
================
*/
static void CreateGalOBJ(StGalOBJ *OBJ, StFAN *Fan, StSTROBJ *Table, float *Pos)
{
    OBJ->ObjectTable = Table;
    OBJ->IsShapeChange = 0;
    OBJ->IsCreate = 0;
    OBJ->KindNum = Table->DrawKindNum;
    OBJ->Flag = FanFlag2ObjFlag(Fan->Flag);
    OBJ->Score = Fan->Score;
    OBJ->JudgeMaskBit = -1;
    sceVu0CopyVector(OBJ->POS, Pos);
}

/*
================
DestroyGalOBJ

Frees a person's object, if there is one
================
*/
static void DestroyGalOBJ(StGalOBJ *OBJ)
{
    if (OBJ->IsCreate) {
        DestroyGalOBJ3D(OBJ);
    }
}

/*
================
DestroyNGalOBJ

The same for a whole group
================
*/
static void DestroyNGalOBJ(StGalOBJ *OBJ, int Nobj)
{
    int ii;

    for (ii = 0; ii < Nobj; ii++) {
        DestroyGalOBJ(&OBJ[ii]);
    }
}

/*
================
MakeRandN

Puts the numbers from 0 to Max - 1 into RandN in a mixed order
================
*/
static void MakeRandN(int Max)
{
    int ii;

    memset(RandN, -1, sizeof(RandN));
    for (ii = 0; ii < Max; ii++) {
        while (1) {
            int nn = rand() % Max;    // our name

            if (RandN[nn] < 0) {
                RandN[nn] = ii;
                break;
            }
        }
    }
}

/*
================
GetRandN

Returns one of these numbers
================
*/
static int GetRandN(int NN)
{
    return RandN[NN];
}

/*
================
OpenGalOBJ

Makes the people of a group, which stand next to each other in a mixed order, some a little further back
================
*/
static void *OpenGalOBJ(StFAN *Fan, StSTROBJ **Table, float PosX, int Nobj)
{
    StGalOBJ *obj;
    sceVu0FVECTOR POS;
    int ii;

    obj = _QmallocDEB(Nobj * sizeof(StGalOBJ), "1test/1gallery.c", 640);
    POS[1] = StrInfo.Off[1];
    if (GalInfo.IsTraining) {
        POS[2] = StrInfo.Off[2] + 4.0;
        for (ii = 0; ii < Nobj; ii++) {
            POS[0] = PosX;
            CreateGalOBJ(&obj[ii], &Fan[ii], Table[ii], POS);
            PosX -= 0.6;
        }
    } else {
        MakeRandN(Nobj);
        for (ii = 0; ii < Nobj; ii++) {
            POS[0] = PosX - GetRandN(ii) * 0.6;
            POS[2] = StrInfo.Off[2] + 4.0 + (rand() & 0x7) * 0.1;
            CreateGalOBJ(&obj[ii], &Fan[ii], Table[ii], POS);
        }
    }
    return obj;
}

/*
================
CloseGalOBJ

Frees the people of a group
================
*/
static void CloseGalOBJ(StGalOBJ *OBJ, int Nobj)
{
    DestroyNGalOBJ(OBJ, Nobj);
    QfreeX(OBJ);
}

/*
================
CreateGalBLOCK

Prepares a group. Returns the fans of the next one.
================
*/
static void *CreateGalBLOCK(StGalBLOCK *Block, StSTRCP *Table, StFAN *Fan)
{
    float xx;
    int no;

    xx = Table->PosX;
    no = GetNobjOfStrBlock(Table->Block);
    Block->BlockTable = Table->Block;
    Block->PosX = xx;
    Block->Nobj = no;
    Block->IsOnScreen = 0;
    Block->GOBJ = OpenGalOBJ(Fan, Table->Block, xx, no);
    Block->Number = GalInfo.BlockNum++;
    Block->IsObjDestroyReq = 0;
    Block->Flag = 0;
    SetStrMapChipPosition(Block->Number, xx);
    SetStrMapChipKind(Block->Number, GetFanRateOfBlock(Block));
    return &Fan[no];
}

/*
================
DestroyGalBLOCK

Frees a group
================
*/
static void DestroyGalBLOCK(StGalBLOCK *Block)
{
    CloseGalOBJ(Block->GOBJ, Block->Nobj);
    Block->GOBJ = NULL;
    Block->Nobj = 0;
}

/*
================
OpenGalBLOCK

Makes all groups of an area
================
*/
static void *OpenGalBLOCK(StSTRCP *Table, StFAN *Fan, int Nblock)
{
    StGalBLOCK *block;
    int ii;

    block = _QmallocDEB(Nblock * sizeof(StGalBLOCK), "1test/1gallery.c", 726);
    for (ii = 0; ii < Nblock; ii++) {
        Fan = CreateGalBLOCK(&block[ii], &Table[ii], Fan);
    }
    return block;
}

/*
================
CloseGalBLOCK

Frees all groups
================
*/
static void CloseGalBLOCK(StGalBLOCK *Block, int Nblock)
{
    int ii;

    for (ii = 0; ii < Nblock; ii++) {
        DestroyGalBLOCK(&Block[ii]);
    }
    QfreeX(Block);
}

/*
================
OpenGallery

Prepares the people of a table, with the fans that the player has won already
================
*/
static void OpenGallery(StSTRCP *Table, StAREAFAN *FanWork, int Training)
{
    int nn;
    StFAN *fan;

    nn = GetNcpOfGalleryTable(Table);
    fan = FanWork->FAN;
    if (Training) {
        GalInfo.IsTraining = 1;
    } else {
        GalInfo.IsTraining = 0;
    }
    GalInfo.Stage = &tEfx;
    GalInfo.BlockNum = 0;
    GalInfo.Nblock = nn;
    GalInfo.TABLE = Table;
    GalInfo.FAN = FanWork;
    GalInfo.Mode = 0;
    GalInfo.BLOCK = OpenGalBLOCK(Table, fan, nn);
}

/*
================
CloseGallery

Frees them
================
*/
static void CloseGallery(void)
{
    CloseGalBLOCK(GalInfo.BLOCK, GalInfo.Nblock);
}

/*
================
OpenStreetGallery

Prepares the people of an area. The street battle calls it at its start.
================
*/
void OpenStreetGallery(int AreaNum)
{
    void *tbl;
    StAREAFAN *fan;    // our name

    tbl = GetGalTableOfAreaNum(AreaNum);
    fan = GetFanWork(AreaNum);
    GalInfo.AreaNum = AreaNum;
    OpenGallery(tbl, fan, StrInfo.IsTraining);
}

/*
================
CloseStreetGallery

Frees them at its end
================
*/
void CloseStreetGallery(void)
{
    CloseGallery();
}

/*
================
DrawGalOBJ

Draws a person, if the camera sees him
================
*/
static void DrawGalOBJ(StGalOBJ *OBJ)
{
    StObj3D *obj;

    obj = &OBJ->O3D;
    Obj3D_calc3D(obj);
    if (CameraViewClipCheck(&pDefaultGC->view_clip, (StVector4 *) Obj3D_getEntriWork(obj)->local_world[3], obj->clip_max_r)) {
        EntryStrSortingDraw(obj);
    }
}

/*
================
DrawGalBLOCK

Draws a group
================
*/
static void DrawGalBLOCK(StGalBLOCK *Block)
{
    StGalOBJ *obj;
    int max;
    int ii;

    max = Block->Nobj;
    obj = Block->GOBJ;
    for (ii = 0; ii < max; ii++) {
        if (obj[ii].IsCreate) {
            DrawGalOBJ(&obj[ii]);
        }
    }
}

/*
================
DrawGallery

Draws all groups that are near enough
================
*/
static void DrawGallery(void)
{
    StGalBLOCK *block;
    int max;
    int ii;

    max = GalInfo.Nblock;
    block = GalInfo.BLOCK;
    for (ii = 0; ii < max; ii++) {
        if (block[ii].IsOnScreen) {
            DrawGalBLOCK(&block[ii]);
        }
    }
}

/*
================
DrawStreetGallery

The same, for the street battle
================
*/
void DrawStreetGallery(void)
{
    DrawGallery();
}

/*
================
OnScreenOfGalBLOCK

Lets a group appear
================
*/
static void OnScreenOfGalBLOCK(StGalBLOCK *BLOCK)
{
    StGalOBJ *obj;
    int max;
    int ii;

    max = BLOCK->Nobj;
    obj = BLOCK->GOBJ;
    for (ii = 0; ii < max; ii++) {
        if (!obj[ii].IsCreate) {
            CreateGalOBJ3D(&obj[ii], 0);
        }
    }
    BLOCK->IsOnScreen = 1;
    BLOCK->IsObjDestroyReq = 0;
}

/*
================
OutScreenOfGalBLOCK

Lets a group disappear. Its objects are freed in the next frame.
================
*/
static void OutScreenOfGalBLOCK(StGalBLOCK *BLOCK)
{
    BLOCK->IsOnScreen = 0;
    BLOCK->IsObjDestroyReq = 1;
}

/*
================
DestroyGalBlocObj

Frees the objects of a group
================
*/
static void DestroyGalBlocObj(StGalBLOCK *BLOCK)
{
    DestroyNGalOBJ(BLOCK->GOBJ, BLOCK->Nobj);
}

/*
================
ExGalBLOCK

Lets a group appear when the car is less than 40 metres away, and disappear when it isn't
================
*/
static void ExGalBLOCK(StGalBLOCK *Block, float PosX)
{
    float dd;

    dd = Block->PosX - PosX;
    Block->Distance = dd;
    if (dd > -40.0 && dd < 40.0) {
        if (!Block->IsOnScreen) {
            OnScreenOfGalBLOCK(Block);
        }
    } else {
        if (Block->IsOnScreen) {
            OutScreenOfGalBLOCK(Block);
        } else if (Block->IsObjDestroyReq) {
            DestroyGalBlocObj(Block);
            Block->IsObjDestroyReq = 0;
        }
    }
}

/*
================
ExJudgeGallery

The same for all groups. PosX is where the car is.
================
*/
static void ExJudgeGallery(float PosX)
{
    StGalBLOCK *block;
    int max;
    int ii;

    max = GalInfo.Nblock;
    block = GalInfo.BLOCK;
    for (ii = 0; ii < max; ii++) {
        ExGalBLOCK(&block[ii], PosX);
    }
}

/*
================
ExGallery

Does what the gallery's mode wants, then moves the people on
================
*/
static void ExGallery(float PosX)
{
    static void (*TBL[])(float) = { ExJudgeGallery, NULL };
    void (*exe)(float);

    exe = TBL[GalInfo.Mode];
    if (exe) {
        (*exe)(PosX);
    }
    AnimationGallery();
}

/*
================
ExStreetGallery

The same, for the street battle, in every frame
================
*/
void ExStreetGallery(float PosX)
{
    ExGallery(PosX);
}

/*
================
CheckScoreUpGalOBJ

Gives a person's points to the car. With 3,000 he becomes a fan.
================
*/
static void CheckScoreUpGalOBJ(StGalOBJ *OBJ, int Score)
{
    int flag;

    flag = OBJ->Flag;
    if (!(flag & 0x1)) {
        int ss = OBJ->Score + Score;

        if (ss >= 3000) {
            flag |= 0x8 | 0x4 | 0x1;
            ss = 3000;
        }
        OBJ->Score = ss;
    }
    flag |= 0x40 | 0x10;
    OBJ->Flag = flag;
}

/*
================
ReactionGalOBJ

Lets a person cheer or grumble. A new fan also sends a heart.
================
*/
static void ReactionGalOBJ(StGalOBJ *OBJ)
{
    int flag;

    flag = OBJ->Flag;
    if (flag & 0x10) {
        if (flag & 0x8) {
            GetHeartGalOBJ(OBJ);
            RequestSndKansei(0x33F02);
        }
        RequestAnimationGalOBJ(OBJ, 1);
    } else {
        RequestAnimationGalOBJ(OBJ, 2);
    }
    OBJ->Flag = flag & ~(0x10 | 0x8);
}

/*
================
ExLastJudgeGalOBJ

Shows what a person thinks when the car has passed; two of three get a bubble
================
*/
static void ExLastJudgeGalOBJ(StGalOBJ *OBJ)
{
    static int nn = 0;
    int ff;

    ff = nn % 3 ? 1 : 0;
    if (OBJ->Flag & 0x4) {
        RequestAnimationGalOBJ(OBJ, 1);
        if (ff) {
            SetFukidashi(OBJ, -0.1f, 11, 30);
        }
        nn++;
    } else if (OBJ->Flag & 0x20) {
        RequestAnimationGalOBJ(OBJ, 1);
        if (ff) {
            SetFukidashi(OBJ, -0.2f, GetGoodFukidashiNum(), 30);
        }
        nn++;
    } else if (!(OBJ->Flag & 0x1)) {
        RequestAnimationGalOBJ(OBJ, 2);
        if (ff) {
            SetFukidashi(OBJ, -0.2f, GetBadFukidashiNum(), 30);
        }
        nn++;
    }
}

/*
================
GetGroupWazaBit

Returns all bits of the kind of trick that WazaBit has a bit of
================
*/
static int GetGroupWazaBit(int WazaBit)
{
    int grp;

    grp = 0;
    if (WazaBit & 0x0000F) {
        grp |= 0x0000F;
    } else if (WazaBit & 0x000F0) {
        grp |= 0x000F0;
    } else if (WazaBit & 0x00F00) {
        grp |= 0x00F00;
    } else if (WazaBit & 0x0F000) {
        grp |= 0x0F000;
    } else if (WazaBit & 0xF0000) {
        grp |= 0xF0000;
    }
    return grp;
}

/*
================
GetGroupName

Returns the name of that kind, for the developer
================
*/
static char *GetGroupName(int WazaBit)
{
    if (WazaBit & 0x0000F) {
        return "4WHOP";
    }
    if (WazaBit & 0x000F0) {
        return "FRONT";
    }
    if (WazaBit & 0x00F00) {
        return "REAR";
    }
    if (WazaBit & 0x0F000) {
        return "SIDE";
    }
    if (WazaBit & 0xF0000) {
        return "F/B";
    }
    return "NONE";
}

/*
================
ExJudgeGalOBJ

Lets a person judge the trick that the car has just done. Each kind of trick counts once.
================
*/
static void ExJudgeGalOBJ(StGalOBJ *OBJ)
{
    int bit;

    bit = GetJudgeWazaBit() & OBJ->JudgeMaskBit;
    if (bit) {
        int score = GetJudgeWazaScore(OBJ->ObjectTable) * StrInfo.ScoreRate;

        if (score > 0) {
            CheckScoreUpGalOBJ(OBJ, score);
            if (!StrInfo.IsTraining) {
                ReactionGalOBJ(OBJ);
            }
            printf("%s,%s=%d\n", GetGroupName(bit), GetGroupName(OBJ->ObjectTable->JudgeBit), score);
        }
        if (bit & OBJ->ObjectTable->JudgeBit) {
            OBJ->Flag |= 0x20;
        }
        OBJ->JudgeMaskBit &= ~GetGroupWazaBit(bit);
    }
}

/*
================
DedashiFukidashiGalBLOCK

Shows the bubbles of a group when the car comes near
================
*/
static void DedashiFukidashiGalBLOCK(StGalBLOCK *Block)
{
    StGalOBJ *obj;
    int max;
    int same;
    int ii;

    max = Block->Nobj;
    same = 0;
    obj = Block->GOBJ;
    for (ii = 0; ii < max; ii++) {
        same &= ~0x20;
        same = DedashiFukidashiGalOBJ(&obj[ii], same);
    }
}

/*
================
ExJudgeGalBLOCK

Lets a group judge
================
*/
static void ExJudgeGalBLOCK(StGalBLOCK *Block)
{
    StGalOBJ *obj;
    int max;
    int ii;

    max = Block->Nobj;
    obj = Block->GOBJ;
    for (ii = 0; ii < max; ii++) {
        ExJudgeGalOBJ(&obj[ii]);
    }
}

/*
================
ExLastJudgeGalBLOCK

Lets a group show what it thinks
================
*/
static void ExLastJudgeGalBLOCK(StGalBLOCK *Block)
{
    StGalOBJ *obj;
    int max;
    int ii;

    max = Block->Nobj;
    obj = Block->GOBJ;
    for (ii = 0; ii < max; ii++) {
        ExLastJudgeGalOBJ(&obj[ii]);
    }
}

/*
================
JudgeGalBLOCK

Does what a group does as the car passes, one step after another: 10 metres before it shows the bubbles, from 3 metres before to 2 behind it judges,
then it shows what it thinks. The bits of Flag are the steps that are done.
================
*/
static void JudgeGalBLOCK(StGalBLOCK *Block)
{
    float dis;
    int flag;

    dis = Block->Distance;
    flag = Block->Flag;
    if (!(flag & 0x1)) {
        if (dis > -10.0) {
            flag |= 0x1;
            DedashiFukidashiGalBLOCK(Block);
        }
    } else if (!(flag & 0x2)) {
        if (dis > -3.0) {
            flag |= 0x2;
        }
    } else if (!(flag & 0x4)) {
        if (dis > 2.0) {
            flag |= 0x4;
        }
        ExJudgeGalBLOCK(Block);
        SetStrMapChipKind(Block->Number, GetFanRateOfBlock(Block));
    } else {
        if (dis > 2.0) {
            if (!GalInfo.IsTraining) {
                ExLastJudgeGalBLOCK(Block);
            }
            flag |= 0x8;
        }
    }
    Block->Flag = flag;
}

/*
================
JudgeStreetGallery

The same for all groups that aren't through with it. The street battle calls it in every frame.
================
*/
void JudgeStreetGallery(void)
{
    StGalBLOCK *block;
    int nn;
    int ii;

    nn = GalInfo.Nblock;
    block = GalInfo.BLOCK;
    for (ii = 0; ii < nn; ii++) {
        if (!(block[ii].Flag & 0x8)) {
            JudgeGalBLOCK(&block[ii]);
        }
    }
}

/*
================
ObjFlag2FanFlag

Turns a person's flag into the one that is saved
================
*/
static int ObjFlag2FanFlag(int Flag)
{
    int ret = Flag & 0x1;    // our name

    return ret;
}

/*
================
GalleryWork2FanWork

Hands the fans over to 1fan.c, which keeps them
================
*/
static void GalleryWork2FanWork(void)
{
    StAREAFAN *afan;
    StFAN *fan;
    StGalBLOCK *block;
    int bmax;
    int bb;

    afan = GalInfo.FAN;
    fan = afan->FAN;
    block = GalInfo.BLOCK;
    bmax = GalInfo.Nblock;
    for (bb = 0; bb < bmax; bb++) {
        StGalOBJ *obj;
        int omax;
        int oo;

        omax = block[bb].Nobj;
        obj = block[bb].GOBJ;
        for (oo = 0; oo < omax; oo++) {
            fan->Score = obj[oo].Score;
            fan->Flag = ObjFlag2FanFlag(obj[oo].Flag);
            fan++;
        }
    }
    afan->TotalFans = GalInfo.TotalFans;
    afan->NewFans = GalInfo.NewFans;
}

/*
================
SaishuuHanteiGallery

Counts the people, the fans, and those who have become fans in this battle
================
*/
static void SaishuuHanteiGallery(void)
{
    StGalBLOCK *block;
    int bmax;
    int new_fan;
    int ttl_fan;
    int ttl_gal;
    int bb;

    block = GalInfo.BLOCK;
    bmax = GalInfo.Nblock;
    ttl_fan = 0;
    ttl_gal = 0;
    new_fan = 0;
    for (bb = 0; bb < bmax; bb++) {
        StGalOBJ *obj;
        int omax;
        int oo;
        int flag;

        omax = block[bb].Nobj;
        obj = block[bb].GOBJ;
        for (oo = 0; oo < omax; oo++) {
            flag = obj[oo].Flag;
            if (flag & 0x4) {
                new_fan++;
                ttl_fan++;
            } else if (flag & 0x2) {
                ttl_fan++;
            }
        }
        ttl_gal += omax;
    }
    GalInfo.TotalGallery = ttl_gal;
    GalInfo.TotalFans = ttl_fan;
    GalInfo.NewFans = new_fan;
}

/*
================
HanteiStreetGallery

Counts the fans at the end of the battle
================
*/
void HanteiStreetGallery(void)
{
    SaishuuHanteiGallery();
    GalleryWork2FanWork();
}

/*
================
InitCirclePosition

Begins an ellipse around the car on which fans will stand; around DisableAngle nobody does
================
*/
static void InitCirclePosition(float DisableAngle, float ScaleX, float ScaleZ)
{
    CircleWK.Angle = -3.1415926f;
    CircleWK.DisableAngle = DisableAngle;
    CircleWK.ScaleX = ScaleX;
    CircleWK.ScaleZ = ScaleZ;
}

/*
================
GetNextCirclePosition

Returns the next place on it
================
*/
static void GetNextCirclePosition(float *POS)
{
    while (1) {
        float dd;

        CircleWK.Angle += 0.4;
        if (CircleWK.Angle > M_PI) {
            CircleWK.ScaleX *= 1.2;
            CircleWK.ScaleX *= 1.2;    // BUG: ScaleZ was meant
        }
        CircleWK.Angle = NORMALIZE_RAD(CircleWK.Angle);
        dd = CircleWK.Angle - CircleWK.DisableAngle;
        dd = NORMALIZE_RAD(dd);
        if (fabsf(dd) > 0.5) {
            POS[0] = cosf(CircleWK.Angle) * CircleWK.ScaleX;
            POS[1] = 0.0f;
            POS[2] = sinf(CircleWK.Angle) * CircleWK.ScaleZ;
            return;
        }
    }
}

/*
================
SetEnddemoGallery

Puts Ngallery fans around a place at the most
================
*/
static void SetEnddemoGallery(float PosX, float PosZ, int Ngallery)
{
    sceVu0FVECTOR vec;
    StGalBLOCK *block;
    int max;
    int bb;

    max = GalInfo.Nblock;
    block = GalInfo.BLOCK;
    InitCirclePosition(-90.0 * M_PI / 180.0, 5.0f, 4.0f);
    for (bb = 0; bb < max; bb++) {
        StGalOBJ *obj;
        int omax;
        int oo;

        omax = block[bb].Nobj;
        obj = block[bb].GOBJ;
        block[bb].IsOnScreen = 1;
        for (oo = 0; oo < omax; oo++) {
            GetNextCirclePosition(vec);
            if (obj[oo].Score >= 3000) {
                obj[oo].POS[0] = PosX + vec[0] + 0.3;
                obj[oo].POS[2] = PosZ + vec[2];
                CreateGalOBJ3D(&obj[oo], 1);
                Ngallery--;
                if (Ngallery <= 0) {
                    return;
                }
            }
        }
    }
}

/*
================
AllOutScreenGallery

Lets all groups disappear
================
*/
static void AllOutScreenGallery(void)
{
    StGalBLOCK *block;
    int max;
    int ii;

    max = GalInfo.Nblock;
    block = GalInfo.BLOCK;
    for (ii = 0; ii < max; ii++) {
        if (block[ii].IsOnScreen) {
            OutScreenOfGalBLOCK(&block[ii]);
        }
    }
}

/*
================
EntryEnddemoGallery

Lets the fans gather around the car for the result
================
*/
static void EntryEnddemoGallery(float PosX, float PosZ, int Ngallery)
{
    GalInfo.Mode = 1;
    AllOutScreenGallery();
    if (!GalInfo.IsTraining) {
        SetEnddemoGallery(PosX, PosZ, Ngallery);
    }
}

/*
================
EntryEnddemoStreetGallery

The same, for the street battle
================
*/
void EntryEnddemoStreetGallery(float PosX, float PosZ, int Ngallery)
{
    EntryEnddemoGallery(PosX, PosZ, Ngallery);
}

/*
================
GetTotalBlockOfGallery

Returns how many groups there are
================
*/
int GetTotalBlockOfGallery(void)
{
    return GalInfo.Nblock;
}

/*
================
GetTotalGalleryOfGallery

Returns how many people there were
================
*/
int GetTotalGalleryOfGallery(void)
{
    return GalInfo.TotalGallery;
}

/*
================
GetNewFansOfGallery

Returns how many have become fans in this battle
================
*/
int GetNewFansOfGallery(void)
{
    return GalInfo.NewFans;
}

/*
================
GetTotalFansOfGallery

Returns how many are fans now
================
*/
int GetTotalFansOfGallery(void)
{
    return GalInfo.TotalFans;
}
