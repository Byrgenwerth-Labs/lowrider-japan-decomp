// camera.c -- a camera: its matrices, where it looks, and what it can see

#include "common.h"
#include "baselib/util/quaternion.h"

/*
================
cameraMakeMatrix

Works out what a camera sees: `screen` leads straight to the pixels, `projection` to -1 to 1, and `viewport` from there to the pixels. `camera` turns places
of the world into those in front of the camera.
================
*/
void cameraMakeMatrix(StCamera *cam, StMatrix *screen, StMatrix *projection, StVector4 *viewport, StMatrix *camera)
{
    float width = pDefaultGC->fb.ww;
    float height = pDefaultGC->fb.hh;
    float dist = width * 0.5f / tanf(cam->viewangle * 0.5f);
    StVector4 wv;

    sceVu0ViewScreenMatrix(&screen->m00, dist, 1.0f, height * 4.0f / (width * 3.0f), 2048.0f, 2048.0f, 1.0f, 16777215.0f, 1.0f, 65536.0f);
    {
        float scale = pDefaultGC->screen.clipZ_near / dist;                 // our name
        float right = width * 0.5f;                                         // our name
        float bottom = height / (height * 4.0f / (width * 3.0f)) * 0.5f;    // our name

        glFrustum(projection, -right * scale, right * scale, bottom * scale, -bottom * scale, pDefaultGC->screen.clipZ_near, pDefaultGC->screen.clipZ_far);
    }
    glViewportv(viewport, width, height, 16777215.0f, 2048.0f, 2048.0f);

    *camera = qtToMatrix(qtConjugate(cam->rot));
    sceVu0ApplyMatrix(&wv.x, &camera->m00, &cam->pos.x);
    camera->m12 = -wv.x;
    camera->m13 = -wv.y;
    camera->m14 = -wv.z;
}

/*
================
cameraMakeMatrixCameraOnly

Works out only the matrix that turns places of the world into those in front of the camera
================
*/
void cameraMakeMatrixCameraOnly(StCamera *cam, StMatrix *camera)
{
    StVector4 wv;

    *camera = qtToMatrix(qtConjugate(cam->rot));
    sceVu0ApplyMatrix(&wv, camera, &cam->pos);
    camera->m12 = -wv.x;
    camera->m13 = -wv.y;
    camera->m14 = -wv.z;
}

/*
================
cameraSetAngleZXY

Turns a camera by three angles in radians: around y first, then x, then z
================
*/
void cameraSetAngleZXY(StCamera *cam, float rx, float ry, float rz)
{
    cam->rot = qtFromYXZ(rx, ry, rz);
}

/*
================
cameraSetPos

Moves a camera
================
*/
void cameraSetPos(StCamera *cam, float vx, float vy, float vz)
{
    cam->pos.x = vx;
    cam->pos.y = vy;
    cam->pos.z = vz;
    cam->pos.w = 1.0f;
}

/*
================
cameraToTarget

Moves a camera to pos and lets it look at target. ydir says where its y axis should point, roughly.
================
*/
void cameraToTarget(StCamera *cam, StVector4 pos, StVector4 target, StVector4 ydir)
{
    StMatrix m;
    StVector4 *xd;
    StVector4 *yd;
    StVector4 *zd;
    StVector4 newydir;

    xd = (StVector4 *) &m.m00;
    yd = (StVector4 *) &m.m04;
    zd = (StVector4 *) &m.m08;

    sceVu0SubVector(&zd->x, &target.x, &pos.x);
    sceVu0Normalize(&zd->x, &zd->x);
    sceVu0Normalize(&yd->x, &ydir.x);
    if (fabs(sceVu0InnerProduct(&yd->x, &zd->x)) < 0.99999f) {
        sceVu0OuterProduct(&xd->x, &yd->x, &zd->x);
    } else {
        newydir = (StVector4) { -zd->y, 0.0f, 0.0f, 0.0f };
        sceVu0OuterProduct(&xd->x, &newydir.x, &zd->x);
    }
    sceVu0Normalize(&xd->x, &xd->x);
    sceVu0OuterProduct(&yd->x, &zd->x, &xd->x);

    cam->rot = qtFromMatrix(m);
    cam->pos = pos;
}

/*
================
cameraToTargetSlerp

The same, but the camera turns by runit at most. guess: `inter` is only half the angle between the two directions.
================
*/
void cameraToTargetSlerp(StCamera *cam, StVector4 pos, StVector4 target, StVector4 ydir, float runit)
{
    StCamera newcam;
    float inter;

    cameraToTarget(&newcam, pos, target, ydir);
    inter = fabs(acosf(cam->rot.x * newcam.rot.x + cam->rot.y * newcam.rot.y + cam->rot.z * newcam.rot.z + cam->rot.w * newcam.rot.w));
    if (inter <= runit) {
        cam->rot = newcam.rot;
    } else {
        cam->rot = qtSlerp(cam->rot, newcam.rot, runit / inter);
    }
    cam->pos = newcam.pos;
}

/*
================
CameraMakeViewClip

Works out the six planes around what a camera sees, up to the distance farclip, for CameraViewClipCheck()
================
*/
void CameraMakeViewClip(StCamera *cam, StViewClip *viewclip, float farclip)
{
    float width = pDefaultGC->fb.ww;
    float height = pDefaultGC->fb.hh;
    float dist = width * 0.5f / tanf(cam->viewangle * 0.5f);
    float h = height / (height * 4.0f / (width * 3.0f)) * 0.5f;
    StVector4 rightside = qtRotateVector(cam->rot, (StVector4) { dist, 0.0f, -(width * 0.5f), 0.0f });
    StVector4 leftside = qtRotateVector(cam->rot, (StVector4) { -dist, 0.0f, -(width * 0.5f), 0.0f });
    StVector4 upside = qtRotateVector(cam->rot, (StVector4) { 0.0f, -dist, -h, 0.0f });
    StVector4 downside = qtRotateVector(cam->rot, (StVector4) { 0.0f, dist, -h, 0.0f });
    StVector4 backside = qtRotateVector(cam->rot, (StVector4) { 0.0f, 0.0f, -1.0f, 0.0f });
    StVector4 frontside = qtRotateVector(cam->rot, (StVector4) { 0.0f, 0.0f, 1.0f, 0.0f });

    sceVu0Normalize(&rightside.x, &rightside.x);
    sceVu0Normalize(&leftside.x, &leftside.x);
    sceVu0Normalize(&upside.x, &upside.x);
    sceVu0Normalize(&downside.x, &downside.x);

    rightside.w = -(rightside.x * cam->pos.x + rightside.y * cam->pos.y + rightside.z * cam->pos.z);
    leftside.w = -(leftside.x * cam->pos.x + leftside.y * cam->pos.y + leftside.z * cam->pos.z);
    upside.w = -(upside.x * cam->pos.x + upside.y * cam->pos.y + upside.z * cam->pos.z);
    downside.w = -(downside.x * cam->pos.x + downside.y * cam->pos.y + downside.z * cam->pos.z);

    {
        StVector4 nearpos = qtRotateVector(cam->rot, (StVector4) { 0.0f, 0.0f, pDefaultGC->screen.clipZ_near, 0.0f });    // our name
        StVector4 farpos = qtRotateVector(cam->rot, (StVector4) { 0.0f, 0.0f, farclip, 0.0f });                           // our name

        sceVu0AddVector(&nearpos.x, &cam->pos.x, &nearpos.x);
        sceVu0AddVector(&farpos.x, &cam->pos.x, &farpos.x);
        backside.w = -(backside.x * nearpos.x + backside.y * nearpos.y + backside.z * nearpos.z);
        frontside.w = -(frontside.x * farpos.x + frontside.y * farpos.y + frontside.z * farpos.z);
    }

    viewclip->n = 0;
    viewclip->plane[viewclip->n++] = backside;
    viewclip->plane[viewclip->n++] = frontside;
    viewclip->plane[viewclip->n++] = rightside;
    viewclip->plane[viewclip->n++] = leftside;
    viewclip->plane[viewclip->n++] = upside;
    viewclip->plane[viewclip->n++] = downside;
}

/*
================
CameraViewClipCheck

Returns whether a camera can see something of a ball around pos with the radius r
================
*/
int CameraViewClipCheck(StViewClip *viewclip, StVector4 *pos, float r)
{
    int ii;
    StVector4 result;

    for (ii = 0; ii < viewclip->n; ii++) {
        sceVu0MulVector(&result, &viewclip->plane[ii], pos);
        if (r < result.x + result.y + result.z + viewclip->plane[ii].w) {
            return 0;
        }
    }
    return 1;
}
