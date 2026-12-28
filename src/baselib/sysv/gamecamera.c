// gamecamera.c -- the cameras of the game: one that follows a car, one that stands beside the road, and one on a crane

#include "common.h"
#include "baselib/util/quaternion.h"

/*
================
gcamDataSet

Sets up a camera from its data. The angles there are in degrees. pos and rot are the place and the direction of the car that it films.
================
*/
void gcamDataSet(StGameCamera *gc, StCameraData *dp, StVector4 pos, StQuat rot)
{
    gc->type = dp->type;
    gc->base.viewangle = dp->viewangle * PI / 180.0f;

    if (dp->type == CAMERATYPE_BODY) {
        StCameraType_body *dt;

        dt = &gc->para.body;
        dt->rel_pos = dp->first;
        dt->rel_rot = qtFromXYZ(dp->second.x * PI / 180.0f, dp->second.y * PI / 180.0f, dp->second.z * PI / 180.0f);
        dt->brot = rot;
    } else if (dp->type == CAMERATYPE_FIX) {
        StCameraType_fix *dt;

        dt = &gc->para.fix;
        dt->fix_pos = dp->first;
        dt->rel_target = dp->second;
        dt->downdir = (StVector4) { 0.0f, 1.0f, 0.0f, 0.0f };
        dt->dist = 100000.0f;
        dt->distflag = 0;
    } else if (dp->type == CAMERATYPE_CRANE) {
        StCameraType_crane *dt;
        StVector4 vpoint;
        StVector4 target;

        dt = &gc->para.crane;
        dt->rel_pos = dp->first;
        dt->rel_pos.w = 0.0f;
        dt->rel_target = dp->second;
        dt->rel_target.w = 0.0f;
        dt->dist = dp->first.w;
        dt->rotate = dp->second.w * PI / 180.0f;

        target = qtRotateVector(rot, dt->rel_target);
        sceVu0AddVector(&target.x, &pos.x, &target.x);
        vpoint = (StVector4) { 0.0f, 0.0f, -1.0f, 0.0f };
        sceVu0ScaleVector(&vpoint.x, &vpoint.x, dt->dist);
        vpoint = qtRotateVector(rot, vpoint);
        sceVu0AddVector(&dt->vpos.x, &target.x, &vpoint.x);

        dt->downdir = (StVector4) { 0.0f, 1.0f, 0.0f, 0.0f };
        dt->rotstep = 0.2f;
        dt->rotstepflag = 1;
        dt->vrotflag = 0;
        cameraToTarget(&gc->base, dt->vpos, target, dt->downdir);
    }
}
