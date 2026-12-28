// 2_gamecamerasupport.c -- chooses between the cameras of the game and steers them with the second pad

#include "common.h"
#include "baselib/util/quaternion.h"

StCameraData sampledata_body[8] = {
    { 1, 63.0f, { 10.5f, -2.0f, 0.0f, 0.0f }, { 20.0f, 5.0f, 0.0f, 0.0f } },
    { 1, 63.0f, { -10.5f, -2.0f, 0.0f, 0.0f }, { 20.0f, -5.0f, 0.0f, 0.0f } },
    { 1, 63.0f, { 10.5f, -2.0f, 0.0f, 0.0f }, { 20.0f, 190.0f, 0.0f, 0.0f } },
    { 1, 63.0f, { -10.5f, -2.0f, 0.0f, 0.0f }, { 20.0f, 170.0f, 0.0f, 0.0f } },
    { 1, 63.0f, { 10.0f, -2.0f, 36.0f, 0.0f }, { 15.0f, 210.0f, 0.0f, 0.0f } },
    { 1, 63.0f, { -10.0f, -2.0f, 36.0f, 0.0f }, { 15.0f, 150.0f, 0.0f, 0.0f } },
    { 1, 63.0f, { 10.0f, -15.0f, 36.0f, 0.0f }, { -15.0f, 195.0f, 0.0f, 0.0f } },
    { 1, 63.0f, { -10.0f, -15.0f, 36.0f, 0.0f }, { -15.0f, 165.0f, 0.0f, 0.0f } }
};
StCameraData sampledata_crane[4] = {
    { 3, 63.0f, { 0.0f, -10.0f, 0.0f, 45.0f }, { 0.0f, -10.0f, 0.0f, 0.0f } },
    { 3, 63.0f, { 0.0f, -10.0f, 0.0f, 45.0f }, { 0.0f, -10.0f, 0.0f, 90.0f } },
    { 3, 63.0f, { 0.0f, -10.0f, 0.0f, 45.0f }, { 0.0f, -10.0f, 0.0f, 180.0f } },
    { 3, 63.0f, { 0.0f, -10.0f, 0.0f, 45.0f }, { 0.0f, -10.0f, 0.0f, 270.0f } }
};
StGameCamera gcam[4];
int gCameraMode;
int gCameraModeSub;
float gCameraCraneRotate;
float gCameraCraneYpos;
float gCameraCraneDist;
float gCameraCraneViewAngle;
static int old_cameramode;

/*
================
GetReplayCamPos

Returns the place of camera idx in a list of StCameraData
================
*/
void *GetReplayCamPos(void *ptr, int idx)
{
    StCameraData *dp;    // our name

    dp = ptr;
    return &dp[idx].first;
}

/*
================
gcamsupportInitCamera

Sets up all cameras for a car at pos that looks in the direction rot. The places beside the road come from sgRoad; without it, those from before stay.
Returns the camera on the crane, which is the one in use now.
================
*/
StCamera *gcamsupportInitCamera(StVector4 pos, StQuat rot, StSG *sgRoad)
{
    gcam[CAMERATYPE_NONE].number = 0;
    gcam[CAMERATYPE_NONE].numbermax = 0;
    gcam[CAMERATYPE_NONE].initdata = NULL;

    gcam[CAMERATYPE_BODY].number = 0;
    gcam[CAMERATYPE_BODY].numbermax = 8;
    gcam[CAMERATYPE_BODY].initdata = sampledata_body;
    gcamDataSet(&gcam[CAMERATYPE_BODY], sampledata_body, pos, rot);

    if (sgRoad) {
        int *pathhead;

        pathhead = (int *) sgRoad->tCaf.hd;
        gcam[CAMERATYPE_FIX].numbermax = pathhead[2];
        gcam[CAMERATYPE_FIX].initdata = (StCameraData *) &pathhead[4];
    }
    gcam[CAMERATYPE_FIX].number = 0;
    gcam[CAMERATYPE_FIX].para.fix.rel_target = (StVector4) { 0.0f, -15.0f, 0.0f, 0.0f };
    gcam[CAMERATYPE_FIX].base.viewangle = 63.0f * PI / 180.0f;
    {
        StVector3 *v3p;     // our name
        StCameraData cd;    // our name

        v3p = GetReplayCamPos(gcam[CAMERATYPE_FIX].initdata, gcam[CAMERATYPE_FIX].number);
        cd.type = CAMERATYPE_FIX;
        cd.viewangle = gcam[CAMERATYPE_FIX].base.viewangle * 180.0f / PI;
        cd.first.x = v3p->x;
        cd.first.y = v3p->y;
        cd.first.z = v3p->z;
        cd.first.w = 0.0f;
        cd.second = gcam[CAMERATYPE_FIX].para.fix.rel_target;
        gcamDataSet(&gcam[CAMERATYPE_FIX], &cd, pos, rot);
    }

    gcam[CAMERATYPE_CRANE].numbermax = 4;
    gcam[CAMERATYPE_CRANE].initdata = sampledata_crane;
    gcam[CAMERATYPE_CRANE].number = 0;
    gcamDataSet(&gcam[CAMERATYPE_CRANE], sampledata_crane, pos, rot);

    old_cameramode = -1;
    gCameraMode = CAMERATYPE_CRANE;
    gCameraModeSub = 0;
    return &gcam[CAMERATYPE_CRANE].base;
}

/*
================
gcamsupportSetMode

Goes over to camera mode with its data number submode, 0 if there is no such one, and returns it. The camera beside the road keeps its number.
================
*/
StGameCamera *gcamsupportSetMode(int mode, int submode, StVector4 pos, StQuat rot)
{
    StGameCamera *gcamp;

    gcamp = &gcam[mode];
    old_cameramode = gCameraMode = mode;

    if (gcamp->type == CAMERATYPE_FIX) {
        gCameraModeSub = gcamp->number;
    } else {
        gCameraModeSub = submode;
        if (gCameraModeSub < 0 || gCameraModeSub >= gcamp->numbermax) {
            gCameraModeSub = 0;
        }
        gcamp->number = gCameraModeSub;
    }

    if (gCameraMode != CAMERATYPE_FIX && gCameraMode != CAMERATYPE_NONE) {
        gcamDataSet(gcamp, &gcamp->initdata[gcamp->number], pos, rot);
    }
    if (gcamp->type == CAMERATYPE_CRANE) {
        gCameraCraneRotate = gcamp->para.crane.rotate;
        gCameraCraneYpos = gcamp->para.crane.rel_pos.y;
        gCameraCraneDist = gcamp->para.crane.dist;
        gCameraCraneViewAngle = gcamp->base.viewangle;
    }
    return gcamp;
}

/*
================
gcamsupportCameraMove

Does everything for the cameras of a frame: reads the second pad, moves the cameras for a car at pos that looks in the direction rot, and hands the
one in use to the graphics context. Returns it.
================
*/
StCamera *gcamsupportCameraMove(StVector4 pos, StQuat rot)
{
    StGameCamera *gcamp;

    if (trg2 & SCE_PADRup) {
        gcamsupportInitCamera(pos, rot, NULL);
    }
    if (trg2 & SCE_PADRleft) {
        gCameraMode++;
        if (gCameraMode >= CAMERATYPE_MAX) {
            gCameraMode = CAMERATYPE_NONE;
        }
        gCameraModeSub = 0;
    }
    if (trg2 & SCE_PADRdown) {
        gCameraModeSub++;
    }
    gcamp = &gcam[gCameraMode];

    if (pad1 & SCE_PADRleft) {
        gcamp->base.viewangle += PI / 360.0f;
        if (gcamp->base.viewangle > PI * 150.0f / 180.0f) {
            gcamp->base.viewangle = PI * 150.0f / 180.0f;
        }
        if (gCameraMode == CAMERATYPE_CRANE) {
            gCameraCraneViewAngle = gcamp->base.viewangle;
        }
    }
    if (pad1 & SCE_PADRup) {
        gcamp->base.viewangle -= PI / 360.0f;
        if (gcamp->base.viewangle < PI / 72.0f) {
            gcamp->base.viewangle = PI / 72.0f;
        }
        if (gCameraMode == CAMERATYPE_CRANE) {
            gCameraCraneViewAngle = gcamp->base.viewangle;
        }
    }

    if (gCameraMode == CAMERATYPE_NONE) {
        gcamp->base = pDefaultGC->camera;
    } else if (gCameraMode == CAMERATYPE_BODY) {
        // nothing under this test in the release
    } else if (gCameraMode == CAMERATYPE_FIX) {
        // nothing under this test in the release
    } else if (gCameraMode == CAMERATYPE_CRANE) {
        int ana;    // our name

        ana = Pad_getAnalogStanderd(tPort[1].tCon[0].cAna[2]);
        gCameraCraneRotate += ana / 100.0f * PI / 180.0f;
        ana = Pad_getAnalogStanderd(tPort[1].tCon[0].cAna[3]);
        gCameraCraneYpos += ana / 50.0f;
        ana = Pad_getAnalogStanderd(tPort[1].tCon[0].cAna[1]);
        gCameraCraneDist += ana / 50.0f;
        if (trg2 & SCE_PADRright) {
            gcamp->para.crane.vrotflag = !gcam[gCameraMode].para.crane.vrotflag;
            gcamp->para.crane.rotstepflag = 1;
        }
    }

    {    // its locals have a block, whose room on the stack isn't free again at the end of the function
        StVector4 target;
        StVector4 vpoint;

        if (old_cameramode != gCameraMode || (gCameraMode != CAMERATYPE_FIX && gcam[gCameraMode].number != gCameraModeSub)) {
            gcamsupportSetMode(gCameraMode, gCameraModeSub, pos, rot);
        }

        if (gCameraMode == CAMERATYPE_CRANE) {
            if (gCameraCraneRotate != gcamp->para.crane.rotate) {
                if (gCameraCraneRotate > PI * 2.0f) {
                    gCameraCraneRotate -= PI * 2.0f;
                }
                if (gCameraCraneRotate < -PI * 2.0f) {
                    gCameraCraneRotate += PI * 2.0f;
                }
                gcamp->para.crane.rotate = gCameraCraneRotate;
                gcamp->para.crane.rotstepflag = 1;
            }
            if (gCameraCraneYpos != gcamp->para.crane.rel_pos.y) {
                gcamp->para.crane.rel_pos.y = gCameraCraneYpos;
                gcamp->para.crane.rotstepflag = 1;
            }
            if (gCameraCraneDist != gcamp->para.crane.dist) {
                if (gCameraCraneDist < 1.0f) {
                    gCameraCraneDist = 1.0f;
                }
                gcamp->para.crane.dist = gCameraCraneDist;
                target = qtRotateVector(rot, gcamp->para.crane.rel_target);
                sceVu0AddVector(&target.x, &pos.x, &target.x);
                sceVu0SubVector(&vpoint.x, &gcamp->para.crane.vpos.x, &target.x);
                vpoint.w = 0.0f;
                sceVu0Normalize(&vpoint.x, &vpoint.x);
                sceVu0ScaleVector(&vpoint.x, &vpoint.x, gcamp->para.crane.dist);
                sceVu0AddVector(&gcamp->para.crane.vpos.x, &target.x, &vpoint.x);
                gcamp->para.crane.rotstepflag = 1;
            }
            if (gcamp->base.viewangle != gCameraCraneViewAngle) {
                gcamp->base.viewangle = gCameraCraneViewAngle;
            }
        }

        gcamBaseCameraSet(&gcam[CAMERATYPE_FIX], pos, rot);
        gcamBaseCameraSet(&gcam[CAMERATYPE_CRANE], pos, rot);
        if (gCameraMode != CAMERATYPE_FIX && gCameraMode != CAMERATYPE_CRANE) {
            gcamBaseCameraSet(gcamp, pos, rot);
        }

        pDefaultGC->camera = gcamp->base;
        pDefaultGC->camera.ang = qtToEulerDegree(gcamp->base.rot);
        return &gcamp->base;
    }
}
