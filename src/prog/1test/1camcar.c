// 1camcar.c -- a camera on a car of its own: it drives after its target at a fixed distance, as if it were pulled. Its table says how far away it is
// and where it looks. Places are in metres here; the camera itself counts in centimetres.

#include "common.h"

static void ExDebug(StCAMCARINFO *Info);
static void InitialCamcarPosition(StCAMCAR *Camcar, float *Qrt);
static void SetTargetPosition(StCAMCAR *Camcar);
static void SetCamcarPosition(StCAMCAR *Camcar);
static void SetCameraPostion(StCAMCAR *Camcar);
static void SetCameraAngle(StCAMCAR *Camcar);
static void SetCameraPerspect(StCAMCAR *Camcar, float Perspect);
static StCAMCAR DefaultCamcar;
static StCAMCAR *CurrentCamcar;

/*
================
ExDebug

Empty
================
*/
static void ExDebug(StCAMCARINFO *Info)
{
}

/*
================
GetCameraSiseiQrt

Works out how something is turned that looks in the direction Muki and leans to the side by Roll
================
*/
void GetCameraSiseiQrt(float *Out, float *Muki, float Roll)
{
    sceVu0FVECTOR qrt1;
    sceVu0FVECTOR qrt2;
    sceVu0FVECTOR vec;

    sceVu0Normalize(vec, Muki);
    VectorArc2QuaternionY_XZ(qrt1, VECTOR_Z_NOR, vec);
    RadianXYZ2Quaternion(qrt2, 0.0f, 0.0f, Roll);
    MultQuaternion(Out, qrt1, qrt2);
}

/*
================
InitialCamcarPosition

Puts the camera's car behind its target, turned by Qrt
================
*/
static void InitialCamcarPosition(StCAMCAR *Camcar, float *Qrt)
{
    sceVu0FVECTOR vec;

    ApplyQuaternion(vec, Qrt, Camcar->Info->Target2CamcarOff);
    sceVu0AddVector(Camcar->Pos, vec, Camcar->TarPos);
    sceVu0ScaleVector(vec, vec, -1.0f);
    GetCameraSiseiQrt(Camcar->Qrt, vec, 0.0f);
}

/*
================
SetTargetPosition

Works out the point at which the camera looks. It is never below the ground.
================
*/
static void SetTargetPosition(StCAMCAR *Camcar)
{
    StCAMTARGET *tar;
    sceVu0FVECTOR vec;

    tar = Camcar->Target;
    sceVu0ApplyMatrix(vec, tar->Matrix, Camcar->Info->TargetOff);
    if (vec[1] > 0.0f) {
        vec[1] = 0.0f;
    }
    sceVu0AddVector(Camcar->TarPos, tar->Position, vec);
}

/*
================
SetCamcarPosition

Pulls the camera's car after its target
================
*/
static void SetCamcarPosition(StCAMCAR *Camcar)
{
    sceVu0FVECTOR vec;
    sceVu0FVECTOR qrt;

    sceVu0SubVector(vec, Camcar->Pos, Camcar->TarPos);
    GetCameraSiseiQrt(qrt, vec, 0.0f);
    ApplyQuaternion(vec, qrt, Camcar->Info->Target2CamcarOff);
    sceVu0AddVector(Camcar->Pos, Camcar->TarPos, vec);
    sceVu0ScaleVector(vec, vec, -1.0f);
    GetCameraSiseiQrt(Camcar->Qrt, vec, 0.0f);
}

/*
================
SetCameraPostion

Puts the camera where the table says, seen from its car
================
*/
static void SetCameraPostion(StCAMCAR *Camcar)
{
    sceVu0FVECTOR qrt;
    sceVu0FVECTOR vec;
    StCamera *cam;

    cam = Camcar->Camera;
    Radian2Quaternion(qrt, Camcar->Info->Target2CameraAngle);
    MultQuaternion(qrt, Camcar->Qrt, qrt);
    ApplyQuaternion(vec, qrt, Camcar->Info->Target2CameraOff);
    sceVu0AddVector(vec, vec, Camcar->TarPos);
    sceVu0ScaleVector(vec, vec, 100.0f);
    cam->pos.x = vec[0];
    cam->pos.y = vec[1];
    cam->pos.z = vec[2];
}

/*
================
SetCameraAngle

Turns the camera to the target
================
*/
static void SetCameraAngle(StCAMCAR *Camcar)
{
    sceVu0FVECTOR vec;
    sceVu0FVECTOR qrt;
    StCamera *cam;

    cam = Camcar->Camera;
    vec[0] = cam->pos.x;
    vec[1] = cam->pos.y;
    vec[2] = cam->pos.z;
    sceVu0DivVector(vec, vec, 100.0f);
    sceVu0SubVector(vec, Camcar->TarPos, vec);
    GetCameraSiseiQrt(qrt, vec, 0.0f);
    cam->rot.x = qrt[0];
    cam->rot.y = qrt[1];
    cam->rot.z = qrt[2];
    cam->rot.w = qrt[3];
}

/*
================
SetCameraPerspect

Sets how wide the camera sees
================
*/
static void SetCameraPerspect(StCAMCAR *Camcar, float Perspect)
{
    StCamera *cam;

    cam = Camcar->Camera;
    cam->viewangle = Perspect;
}

/*
================
EntryCameraCar

Begins to follow a target. Without a car it takes its own; without a table the camera stays where it is.
================
*/
void EntryCameraCar(void *Camcar, StCamera *Camera, StCAMTARGET *Target, StCAMCARINFO *Info)
{
    sceVu0FVECTOR qrt;

    if (Camcar == NULL) {
        Camcar = &DefaultCamcar;
    }
    CurrentCamcar = Camcar;
    CurrentCamcar->Camera = Camera;
    CurrentCamcar->Target = Target;
    CurrentCamcar->Info = Info;
    if (Info) {
        CurrentCamcar->Flag = Info->Flag;
        Radian2Quaternion(qrt, Info->InitialCamcarAngle);
        SetTargetPosition(CurrentCamcar);
        InitialCamcarPosition(CurrentCamcar, qrt);
        SetCameraPostion(CurrentCamcar);
        SetCameraAngle(CurrentCamcar);
        SetCameraPerspect(CurrentCamcar, Info->Perspect);
    }
}

/*
================
ExCameraCar

Moves the camera on. With the flag 0x1 in its table it stands and only turns. The street battle calls it in every frame.
================
*/
void ExCameraCar(void)
{
    if (CurrentCamcar->Info) {
        ExDebug(CurrentCamcar->Info);
        SetTargetPosition(CurrentCamcar);
        if (!(CurrentCamcar->Flag & 0x1)) {
            SetCamcarPosition(CurrentCamcar);
            SetCameraPostion(CurrentCamcar);
            SetCameraPerspect(CurrentCamcar, CurrentCamcar->Info->Perspect);
        }
        SetCameraAngle(CurrentCamcar);
    }
}

/*
================
InitCameraCar

Begins without a target
================
*/
void InitCameraCar(void)
{
    CurrentCamcar = &DefaultCamcar;
    DefaultCamcar.Info = NULL;
}
