// 5cameffect.c -- the camera while a special trick is shown

#include "common.h"

static void position_camera(int playerID);
static void boolet_camera(int playerID, int fr);
static void move_cam_pos(StVector4 *pos, StVector4 *toPos);
static void zoom_front_camera(int playerID);
static StQuat tCamRot;
static StVector4 tCamPos;

/*
================
position_camera

Flies once around the front of a car. While the margin runs it glides there from where the camera was.
================
*/
static void position_camera(int playerID)
{
    float *vec1;
    float *vec2;
    StCamera *cam;
    StVector4 t1pos;
    StVector4 t2pos;
    StVector4 target;
    StVector4 pos;
    StQuat sQt;
    StQuat eQt;
    StQuat aQt;
    float mPer;
    float ePer;
    float eang;

    vec1 = (float *) GetEdgePositionOfCarobj(GetCarObject(playerID), 4);
    vec2 = (float *) GetEdgePositionOfCarobj(GetCarObject(playerID), 5);
    t1pos.y = vec1[1] * 100.0f;
    t1pos.x = vec1[0] * 100.0f;
    t1pos.z = vec1[2] * 100.0f;
    t2pos.y = vec2[1] * 100.0f;
    t2pos.x = vec2[0] * 100.0f;
    t2pos.z = vec2[2] * 100.0f;
    mPer = tDanceCtrl.effectMargin / (float) tDanceCtrl.effectFeats.lifeTime;
    ePer = tDanceCtrl.effectTimer / (float) tDanceCtrl.effectFeats.lifeTime;
    eang = ePer * (PI * 2.0f);
    sceVu0InterVector(&target.x, &t1pos.x, &t2pos.x, 0.5f);
    pos.x = target.x + sinf(eang) * 600.0f;
    pos.z = target.z + -cosf(eang) * 400.0f;
    pos.y = -(target.y + sinf(-eang) * 200.0f + 260.0f);
    cam = &pDefaultGC->camera;
    if (tDanceCtrl.effectMargin == tDanceCtrl.effectFeats.marginTime) {
        tCamRot = cam->rot;
        tCamPos = cam->pos;
    }
    sQt = tCamRot;
    eQt = qtFromVector(tCamPos, pos);
    aQt = qtSlerp(sQt, eQt, mPer - 1.0f);
    cam->pos.x = tCamPos.x + (tCamPos.x - pos.x) * (mPer - 1.0f);
    cam->pos.z = tCamPos.z + (tCamPos.z - pos.z) * (mPer - 1.0f);
    cam->pos.y = tCamPos.y + (tCamPos.y - pos.y) * (mPer - 1.0f);
    cam->rot = aQt;
}

/*
================
boolet_camera

Flies a third of the way around the front (fr 0) or the rear (1) of a car, close to the ground, and looks at it
================
*/
static void boolet_camera(int playerID, int fr)
{
    float *vec1;
    float *vec2;
    StVector4 upv = { 0.0f, 1.0f, 0.0f, 1.0f };
    StVector4 t1pos;
    StVector4 t2pos;
    StVector4 target;
    StVector4 pos;
    float nowPer;
    float rr;

    vec1 = (float *) GetEdgePositionOfCarobj(GetCarObject(playerID), 4);
    vec2 = (float *) GetEdgePositionOfCarobj(GetCarObject(playerID), 5);
    if (fr == 1) {
        vec1 = (float *) GetEdgePositionOfCarobj(GetCarObject(playerID), 6);
        vec2 = (float *) GetEdgePositionOfCarobj(GetCarObject(playerID), 7);
    }
    t1pos.y = vec1[1] * 100.0f;
    t1pos.x = vec1[0] * 100.0f;
    t1pos.z = vec1[2] * 100.0f;
    t2pos.y = vec2[1] * 100.0f;
    t2pos.x = vec2[0] * 100.0f;
    t2pos.z = vec2[2] * 100.0f;
    nowPer = tDanceCtrl.effectTimer / (float) tDanceCtrl.effectFeats.lifeTime;
    rr = nowPer * 0.35f * (PI * 2.0f);
    sceVu0InterVector(&target.x, &t1pos.x, &t2pos.x, 0.5f);
    pos.x = target.x + sinf(rr) * 600.0f;
    pos.z = target.z + -cosf(rr) * 400.0f;
    pos.y = -(target.y + sinf(-rr) * 2.0f + 30.0f);
    pDefaultGC->camera.pos.x = pos.x;
    pDefaultGC->camera.pos.z = pos.z;
    pDefaultGC->camera.pos.y = pos.y;
    cameraToTarget(&pDefaultGC->camera, pDefaultGC->camera.pos, target, upv);
}

/*
================
move_cam_pos

Moves a place a fiftieth of the way towards another one
================
*/
static void move_cam_pos(StVector4 *pos, StVector4 *toPos)
{
    StVector4 sub;

    sceVu0SubVector(&sub.x, &toPos->x, &pos->x);
    sceVu0ScaleVector(&sub.x, &sub.x, 0.02f);
    sceVu0AddVector(&pos->x, &pos->x, &sub.x);
}

/*
================
play_cameraEffect

Moves the camera while a player's special trick is shown. fr says whether it is the front's (0) or the rear's.
cameraType: 0 around the car, 1 past its end close to the ground, 2 sinking slowly.
================
*/
void play_cameraEffect(int playerID, int fr, int cameraType)
{
    switch (cameraType) {
    case 0:
        position_camera(playerID);
        break;
    case 1:
        boolet_camera(playerID, fr);
        break;
    case 2:
        zoom_front_camera(playerID);
        break;
    }
}
