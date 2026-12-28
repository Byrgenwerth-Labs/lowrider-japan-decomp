// 1strcam.c -- the camera of the street battles, which changes with the way that the car has gone

#include "common.h"

static void CarMuki2Matrix(float (*Out)[4], StCAROBJ *Car);
static void ChangePadCamera(void);
static void ChangeDistanceCamera(void);
static StCAMCARINFO CTBL_NEAR_START = {
    { 0.0f, 150.0 * M_PI / 180.0 }, { 0.0f, -120.0 * M_PI / 180.0 }, { 0.0f, 0.0f, 3.0f }, { 0.0f, -1.2f, 10.0f }, { 0.0f, -2.5f, 1.0f }, 1.0f, 0
};
static StCAMCARINFO CTBL_NEAR_ZOOM1 = {
    { 0.0f, 110.0 * M_PI / 180.0 }, { 0.0f, -145.0 * M_PI / 180.0 }, { 0.0f, 0.0f, 10.0f }, { 0.0f, -1.49f, 27.63f }, { 0.0f, -1.1f, 0.88f }, 0.24f, 0
};
static StCAMCARINFO CTBL_NEAR_USHIRO1 = {
    { 0.0f, 110.0 * M_PI / 180.0 }, { 0.0f, -141.0 * M_PI / 180.0 }, { 0.0f, 0.0f, 4.0f }, { 0.0f, -2.3f, 18.9f }, { 0.0f, -1.0f }, 0.4f, 0
};
static StCAMCARINFO CTBL_NEAR_TOOME = {
    { 0.0f, 130.0 * M_PI / 180.0 }, { 0.0f, -116.0 * M_PI / 180.0 }, { 0.0f, 0.0f, 4.0f }, { 0.0f, -12.1f, 41.32f }, { 0.0f, -2.36f, 0.75f }, 0.28f, 0
};
static StCAMCARINFO CTBL_NEAR_GOAL = {
    { 0.0f, 120.0 * M_PI / 180.0 }, { 0.0f, -155.0 * M_PI / 180.0 }, { 0.0f, 0.0f, 3.0f }, { 0.0f, 1.8f, 10.0f }, { 0.0f, -2.5f, 1.0f }, 1.0f, 0
};
static StCAMCARINFO CTBL_SATUEI = {
    { 0.0f, 120.0 * M_PI / 180.0 }, { 0.0f, -166.0 * M_PI / 180.0 }, { 0.0f, 0.0f, 5.0f }, { 0.0f, -0.23f, 12.8f }, { 0.0f, -1.0f }, 0.4f, 0
};
static StCAMCARINFO CTBL_FAR_START = {
    { 0.0f, 150.0 * M_PI / 180.0 }, { 0.0f, -118.0 * M_PI / 180.0 }, { 0.0f, 0.0f, 3.0f }, { 0.0f, -4.35f, 18.3f }, { 0.0f, -3.9f, 1.0f }, 1.0f, 0
};
static StCAMCARINFO CTBL_FAR_FUKAN = {
    { 0.0f, 110.0 * M_PI / 180.0 }, { 0.0f, -114.0 * M_PI / 180.0 }, { 0.0f, 0.0f, 2.0f }, { 0.0f, -13.7f, 37.3f }, { 0.0f, -4.63f, -1.0f }, 0.5f, 0
};
static StCAMCARINFO CTBL_FAR_YOKO = {
    { 0.0f, 120.0 * M_PI / 180.0 }, { 0.0f, -128.0 * M_PI / 180.0 }, { 0.0f, 0.0f, 7.0f }, { 0.0f, 0.74f, 21.42f }, { 0.0f, -3.18f }, 0.58f, 0
};
static StCAMCARINFO CTBL_FAR_ZOOM = {
    { 0.0f, 110.0 * M_PI / 180.0 }, { 0.0f, -115.0 * M_PI / 180.0 }, { 0.0f, 0.0f, 2.0f }, { 0.0f, 1.46f, 9.0f }, { 0.0f, -2.1f, 0.8f }, 1.0f, 0
};
static StCAMCARINFO CTBL_FAR_GOAL = {
    { 0.0f, 110.0 * M_PI / 180.0 }, { 0.0f, -155.0 * M_PI / 180.0 }, { 0.0f, 0.0f, 3.0f }, { 0.0f, 1.8f, 10.0f }, { 0.0f, -2.5f, 1.0f }, 1.0f, 0
};
static StCAMCARINFO CTBL_FAR_SATUEI = {
    { 0.0f, 90.0 * M_PI / 180.0 }, { 0.0f, -166.0 * M_PI / 180.0 }, { 0.0f, 0.0f, 5.0f }, { 0.0f, -0.23f, 12.8f }, { 0.0f, -1.0f }, 0.4f, 0
};
static StAREATBL NEAR_CAM_TABLES[] = {
    { 20.0f, &CTBL_NEAR_START },
    { -5.0f, &CTBL_NEAR_ZOOM1 },
    { -30.0f, &CTBL_NEAR_TOOME },
    { -60.0f, &CTBL_NEAR_ZOOM1 },
    { -70.0f, (StCAMCARINFO *) -1 },
    { -75.0f, &CTBL_NEAR_TOOME },
    { -110.0f, &CTBL_NEAR_USHIRO1 },
    { -140.0f, (StCAMCARINFO *) -1 },
    { -145.0f, &CTBL_NEAR_ZOOM1 },
    { -160.0f, &CTBL_NEAR_USHIRO1 },
    { -190.0f, &CTBL_NEAR_GOAL },
    { -200.0f, (StCAMCARINFO *) -1 },
    { -3000.0f, &CTBL_NEAR_ZOOM1 }
};
static StAREATBL FAR_CAM_TABLES[] = {
    { 20.0f, &CTBL_FAR_START },
    { -5.0f, &CTBL_FAR_ZOOM },
    { -30.0f, &CTBL_FAR_FUKAN },
    { -60.0f, &CTBL_FAR_YOKO },
    { -70.0f, (StCAMCARINFO *) -1 },
    { -75.0f, &CTBL_FAR_ZOOM },
    { -110.0f, &CTBL_FAR_YOKO },
    { -140.0f, (StCAMCARINFO *) -1 },
    { -145.0f, &CTBL_FAR_FUKAN },
    { -160.0f, &CTBL_FAR_YOKO },
    { -190.0f, &CTBL_FAR_GOAL },
    { -200.0f, (StCAMCARINFO *) -1 },
    { -3000.0f, &CTBL_FAR_FUKAN }
};
static StAREATBL *AREA_CAM_TBL[] =
        { NEAR_CAM_TABLES, NEAR_CAM_TABLES, NEAR_CAM_TABLES, NEAR_CAM_TABLES, NEAR_CAM_TABLES, FAR_CAM_TABLES };
static StCAMTARGET TAR;
static StSTRCAM CamInfo;

/*
================
GetCameraAngleY

Returns the direction in which the camera looks, seen from above. Nothing in the game calls it.
================
*/
float GetCameraAngleY(void)
{
    sceVu0FVECTOR vec;

    ApplyQuaternion(vec, &pDefaultGC->camera.rot.x, VECTOR_Z_NOR);
    return atan2f(vec[0], vec[2]);
}

/*
================
CarMuki2Matrix

Turns the direction of a car into a matrix
================
*/
static void CarMuki2Matrix(float (*Out)[4], StCAROBJ *Car)
{
    sceVu0RotMatrixY(Out, MATRIX_UNIT, Car->ANGLE.Muki);
}

/*
================
EntryStreetCamera

Points the camera at a car, from the place that a table of 1camcar.c says. Without a table it stays where it is.
================
*/
void EntryStreetCamera(void *Car, void *Table)
{
    sceVu0CopyVector(TAR.Position, ((StCAROBJ *) Car)->POS.ModelPosition);
    TAR.Position[1] = 0.0f;
    CarMuki2Matrix(TAR.Matrix, Car);
    EntryCameraCar(NULL, &pDefaultGC->camera, &TAR, Table);
}

/*
================
ExStreetCamera

Moves the camera on with the car
================
*/
void ExStreetCamera(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    TAR.Position[0] = car->POS.ModelPosition[0];
    ExCameraCar();
}

/*
================
ChangePadCamera

The start button goes on to the next of six cameras. Nothing in the game calls it.
================
*/
static void ChangePadCamera(void)
{
    static StCAMCARINFO *TBL[6] = { &CTBL_FAR_START, &CTBL_FAR_FUKAN, &CTBL_FAR_YOKO, &CTBL_FAR_ZOOM, &CTBL_FAR_GOAL, &CTBL_SATUEI };
    int max;

    if (trg1 & SCE_PADLup) {
        max = sizeof(TBL) / sizeof(TBL[0]);
        CamInfo.PadCamNum++;
        CamInfo.PadCamNum %= max;
        EntryStreetCamera(StrInfo.Car, TBL[CamInfo.PadCamNum]);
    }
}

/*
================
ChangeDistanceCamera

Takes the next camera of the area's list when the car has come far enough. An entry can also be the number of a scene that is shown first; -1 lets the
camera stand still.
================
*/
static void ChangeDistanceCamera(void)
{
    if (CamInfo.IsEffect) {
        if (IsEndOfStreetDemo(CamInfo.EffectNum)) {
            CamInfo.IsEffect = 0;
        }
    } else {
        StAREATBL *area = AREA_CAM_TBL[StrInfo.AreaNum];
        StCAMCARINFO *tbl;

        if (GetCarPositionX() < area[CamInfo.Distance].Distance) {
            tbl = area[CamInfo.Distance].TABLE;
            if ((int) tbl == -1) {
                EntryStreetCamera(StrInfo.Car, NULL);
            } else if ((int) tbl < 10) {
                CamInfo.EffectNum = (int) tbl;
                CamInfo.IsEffect = 1;
                EntryStreetDemo((int) tbl);
                EntryStreetCamera(StrInfo.Car, NULL);
            } else {
                EntryStreetCamera(StrInfo.Car, tbl);
            }
            CamInfo.Distance++;
        }
    }
}

/*
================
ExStreetCameraManager

Changes the camera when it is time. The street battle calls it in every frame.
================
*/
void ExStreetCameraManager(void)
{
    ChangeDistanceCamera();
}

/*
================
InitStreetCamera

Begins with the first camera
================
*/
void InitStreetCamera(void)
{
    CamInfo.Distance = 0;
    CamInfo.PadCamNum = 0;
    CamInfo.IsEffect = 0;
}
