// 1strsub.c -- what the street battles need: the scenes that are shown in between, where the car is, the result, the people's bubbles

#include "common.h"
#include "baselib/sysv/sg.h"

static void DrawResultFan(void);
static void DrawResultTraining(void);
static void DrawStreetObj3d(StObj3D *OBJ);
static int StreetCarPathNum(void);
static StFukiINFO FukiINFO;

/*
================
CheckEnableDemo

Finds out whether the stage has scenes to show. Without them the functions below do nothing.
================
*/
void CheckEnableDemo(void)
{
    if (((StEfxStage *) StrInfo.StageEff)->sg_bg->tPackKF.num != 0) {
        StrInfo.IsEnableDemo = 1;
    } else {
        StrInfo.IsEnableDemo = 0;
    }
}

/*
================
EntryStreetDemo

Shows a scene of the stage once
================
*/
void EntryStreetDemo(int Number)
{
    if (StrInfo.IsEnableDemo) {
        EfxStage_ReqAnim(StrInfo.StageEff, Number, 0, 1);
    }
}

/*
================
EntryStreetDemo2

The same with a pause in front of it. Nothing in the game calls it.
================
*/
void EntryStreetDemo2(int Number)
{
    if (StrInfo.IsEnableDemo) {
        EfxStage_ReqAnim(StrInfo.StageEff, Number, 500, 1);
    }
}

/*
================
EntryStreetAllDemo

Starts all scenes of the stage from number 4 on, which go on by the street
================
*/
void EntryStreetAllDemo(void)
{
    StSG *sg;
    int nn;
    int ii;

    sg = ((StEfxStage *) StrInfo.StageEff)->sg_bg;
    nn = SG_getAnimNum(sg);
    for (ii = 4; ii < nn; ii++) {
        EfxStage_ReqAnim(StrInfo.StageEff, ii, 500, 1);
    }
}

/*
================
KillStreetDemo

Ends a scene
================
*/
void KillStreetDemo(int Number)
{
    if (StrInfo.IsEnableDemo) {
        EfxAnim_killEv(((StEfxStage *) StrInfo.StageEff)->sg_bg, Number);
    }
}

/*
================
IsEndOfStreetDemo

Returns whether a scene is over. Without scenes it always is.
================
*/
int IsEndOfStreetDemo(int Number)
{
    if (StrInfo.IsEnableDemo) {
        return EfxAnim_isPlay(((StEfxStage *) StrInfo.StageEff)->sg_bg, Number) == 0;
    } else {
        return 1;
    }
}

/*
================
GetCarPositionX

Returns how far the car has come: it starts at 0 and drives to about -210
================
*/
float GetCarPositionX(void)
{
    return StrInfo.Car->POS.ModelPosition[0];
}

/*
================
IsStreetMap

Returns whether the stage is a street
================
*/
int IsStreetMap(void)
{
    int stage = TableInterface_CurrentStage();    // our name

    return stage == GT_RESOURCE_SCENARIO_STAGE_STREET;
}

/*
================
IsGoalStreet

Returns whether the car has reached the goal
================
*/
int IsGoalStreet(void)
{
    if (GetCarPositionX() < -205.0) {
        return 1;
    }
    return 0;
}

/*
================
IsEndLine

Returns whether the car has come to the end of the street
================
*/
int IsEndLine(void)
{
    if (GetCarPositionX() < -210.0) {
        return 1;
    }
    return 0;
}

/*
================
DrawResultFan

Writes how many people there were, how many have become fans now, and how many aren't fans
================
*/
static void DrawResultFan(void)
{
    Fix_selFont(128, 1);
    {
        int ttl;    // our name
        int nf;     // our name
        int tf;     // our name
        char str[128];    // our name

        ttl = GetTotalGalleryOfGallery();
        nf = GetNewFansOfGallery();
        tf = GetTotalFansOfGallery();

        sprintf(str, "TOTAL GALLERIES  : %4d", ttl);
        Fix_putRGBA(-150, -42, str, 255, 255, 255, 255);

        sprintf(str, "YOU GOT NEW FANS : %4d", nf);
        Fix_putRGBA(-150, -26, str, 255, 255, 255, 255);

        sprintf(str, "NOT YOUR FANS    : %4d", ttl - tf);
        Fix_putRGBA(-150, -10, str, 255, 255, 255, 255);
    }
    Fix_selFont(128, 0);
}

/*
================
DrawResultTraining

Writes how many pylons there were in the training and how many of them count
================
*/
static void DrawResultTraining(void)
{
    Fix_selFont(128, 1);
    {
        char str[128];    // our name

        sprintf(str, "TOTAL PYLON  : %4d", GetTotalGalleryOfGallery());
        Fix_putRGBA(-130, -32, str, 255, 255, 255, 255);

        sprintf(str, "CLEAR PYLON  : %4d", GetTotalFansOfGallery());
        Fix_putRGBA(-130, -16, str, 255, 255, 255, 255);
    }
    Fix_selFont(128, 0);
}

/*
================
ExKamifubuki

Lets confetti fall on the car
================
*/
void ExKamifubuki(void)
{
    sceVu0FVECTOR vec;

    sceVu0CopyVector(vec, StrInfo.Car->POS.ModelPosition);
    vec[0] += (rand() & 0xFF) / 128.0 - 1.0;
    vec[1] += -8.0f;
    sceVu0ScaleVector(vec, vec, 100.0f);
    ReqConfetti((StVector4 *) vec, 30);
}

/*
================
GetDistanceOfCameraToObj

Returns how far an object is from the camera
================
*/
float GetDistanceOfCameraToObj(void *OBJ, void *Camera)
{
    sceVu0FVECTOR vec;

    vec[0] = ((StObj3D *) OBJ)->pos.x - ((StCamera *) Camera)->pos.x;
    vec[1] = ((StObj3D *) OBJ)->pos.y - ((StCamera *) Camera)->pos.y;
    vec[2] = ((StObj3D *) OBJ)->pos.z - ((StCamera *) Camera)->pos.z;
    return GetVectorLength(vec);
}

/*
================
DrawStreetObj3d

Draws an object with its picture
================
*/
static void DrawStreetObj3d(StObj3D *OBJ)
{
    Image_vif1entry(Image_getImage(OBJ->tex1_grp, OBJ->tex1_id));
    Vif1_entryObj3D(OBJ);
}

/*
================
EntryStrSortingDraw

Draws an object later, sorted by its distance from the camera: for those that one can see through
================
*/
void EntryStrSortingDraw(void *Object)
{
    float dis;

    dis = GetDistanceOfCameraToObj(Object, &pDefaultGC->camera);
    dis = dis * 5.0;
    if (dis < 0.0f) {
        dis = 0.0f;
    }
    if (dis > 65535.0f) {
        dis = 65535.0f;
    }
    EntrySortingDraw(dis, Object, DrawStreetObj3d);
}

/*
================
StreetCarPathNum

Returns which object of the stage has the path that the car drives along, or -1
================
*/
static int StreetCarPathNum(void)
{
    int ii;

    for (ii = 0; ii < tSG_BG.num_obj; ii++) {
        StScn *scn;    // our name

        scn = &tSG_BG.tScnf.data[ii];
        if (scn->game_flag & 0x0001) {
            return ii;
        }
    }
    return -1;
}

/*
================
InitStreetAutopilot

Lets the car drive by itself along the path of the stage
================
*/
void InitStreetAutopilot(void)
{
    InitialAutopilotCarobj(StrInfo.Car, tEfx.sg_bg, 0, StreetCarPathNum());
}

/*
================
OpenFukidashiManager

Begins without bubbles
================
*/
void OpenFukidashiManager(void)
{
    FukiINFO.Nreq = FukiINFO.Point = 0;
    FukiINFO.Timer = 0;
}

/*
================
CloseFukidashiManager

Empty
================
*/
void CloseFukidashiManager(void)
{
}

/*
================
ExFukidashiManager

Shows the next bubble that was asked for, one in eleven frames. The street battle calls it in every frame.
================
*/
void ExFukidashiManager(void)
{
    if (FukiINFO.Nreq > 0) {
        FukiINFO.Timer++;
        if (FukiINFO.Timer > 10) {
            StFukiOBJ *obj;

            obj = &FukiINFO.OBJ[FukiINFO.Point % 30];
            ReqEvFukidashi(obj->Type, obj->POS[0], obj->POS[1], obj->POS[2], obj->Time);
            FukiINFO.Point++;
            FukiINFO.Nreq--;
            FukiINFO.Timer = 0;
        }
    }
}

/*
================
RequestFukidashi

Asks for a bubble over somebody's head, see ReqEvFukidashi(). When 30 are waiting already it is left out.
================
*/
void RequestFukidashi(int Type, int Time, float PosX, float PosY, float PosZ)
{
    if (FukiINFO.Nreq < 30) {
        StFukiOBJ *obj;

        obj = &FukiINFO.OBJ[(FukiINFO.Point + FukiINFO.Nreq) % 30];
        obj->Type = Type;
        obj->Time = Time;
        obj->POS[0] = PosX;
        obj->POS[1] = PosY;
        obj->POS[2] = PosZ;
        FukiINFO.Nreq++;
    }
}
