// camcon.c -- a camera that follows something: looks at it, circles around it, or is drawn behind it by a rope

#include "common.h"
#include "baselib/util/mathu.h"

/*
================
CamCon_init0

Sets up a camera controller that does nothing yet
================
*/
void CamCon_init0(StCamCon *ccon)
{
    memset(ccon, 0, sizeof(StCamCon));

    ccon->vec_up = (StVector4) { 0.0f, 1.0f, 0.0f, 1.0f };
    ccon->toGo.rot = qtBase;

    ccon->res = 0.0f;
    ccon->res_max = 0.005f;
    ccon->res_ac = 0.0001f;
}

/*
================
CamCon_reset

Puts the controller at the place of its camera, and does one step from there. default_cam is not used.
================
*/
void CamCon_reset(StCamCon *ccon, StCamera *default_cam)
{
    ccon->now = *ccon->set_camera;
    ccon->toGo = *ccon->set_camera;
    ccon->res = 0.002f;

    CamCon_calc(ccon);
    ccon->now = ccon->toGo;
}

/*
================
CamCon_create

Sets up a controller for the camera default_cam, which it starts from. The caller sets its flags: 0x1 looks at the target, 0x2 is a crane, 0x4 a rope,
0x8 a rod.
================
*/
void CamCon_create(StCamCon *ccon, StCamera *default_cam)
{
    CamCon_init0(ccon);
    ccon->set_camera = default_cam;
    CamCon_reset(ccon, default_cam);
}

/*
================
CamCon_destroy

Clears a camera controller
================
*/
void CamCon_destroy(StCamCon *ccon)
{
    memset(ccon, 0, sizeof(StCamCon));
}

/*
================
CamCon_complement_pos

Moves the camera a twenty-fourth of the way to where it should be
================
*/
void CamCon_complement_pos(StCamCon *ccon)
{
    StVector4 sub;

    sceVu0SubVector(&sub.x, &ccon->toGo.pos.x, &ccon->now.pos.x);
    sceVu0ScaleVector(&sub.x, &sub.x, 0.042f);
    sceVu0AddVector(&ccon->now.pos.x, &ccon->now.pos.x, &sub.x);

    return;
}

/*
================
CamCon_calc_ang

Turns the camera towards its target
================
*/
void CamCon_calc_ang(StCamCon *ccon)
{
    cameraToTarget(&ccon->toGo, ccon->toGo.pos, ccon->target_pos, ccon->vec_up);
    ccon->now.rot = qtSlerp(ccon->toGo.rot, ccon->now.rot, 0.00018f);
}

/*
================
CamCon_calc_crane

Puts the camera on a circle around the target: crane_r is the angle, crane_len the distance, crane_hi the height
================
*/
void CamCon_calc_crane(StCamCon *ccon)
{
    ccon->toGo.pos.x = ccon->target_pos.x + sinf(ccon->crane_r) * ccon->crane_len;
    ccon->toGo.pos.z = ccon->target_pos.z + cosf(ccon->crane_r) * ccon->crane_len;
    ccon->toGo.pos.y = ccon->crane_hi;
}

/*
================
CamCon_calc_rope

Draws the camera along the ground behind the target when that is farther away than the rope is long. With a negative length the camera stays.
================
*/
void CamCon_calc_rope(StCamCon *ccon)
{
    float ang;
    float dist;
    int ff;

    if (ccon->toGo.pos.y < -20.0f) {
        ccon->toGo.pos.y += 0.5f;
    }

    if (ccon->rope_len < 0.0f) {
        ccon->toGo.pos = ccon->now.pos;
        return;
    }

    dist = vecDistance(&ccon->target_pos, &ccon->now.pos);    // nothing reads it: what counts is the distance on the ground
    ff = ccon->target_pos.x - ccon->now.pos.x;
    dist = ff * ff;
    ff = ccon->target_pos.z - ccon->now.pos.z;
    dist += ff * ff;
    dist = sqrtf(dist);

    if (dist < ccon->rope_len) {
        return;
    }

    dist -= ccon->rope_len;
    ang = atan2f(ccon->target_pos.x - ccon->now.pos.x, ccon->target_pos.z - ccon->now.pos.z);

    ccon->toGo.pos.x = ccon->now.pos.x + sinf(ang) * dist;
    ccon->toGo.pos.z = ccon->now.pos.z + cosf(ang) * dist;
}

/*
================
CamCon_calc_rod

Does nothing
================
*/
void CamCon_calc_rod(StCamCon *ccon)
{
}

/*
================
CamCon_calc

Does one step: where the camera should be, as its flags say, then a part of the way there
================
*/
void CamCon_calc(StCamCon *ccon)
{
    if (ccon->flag & 0x4) {
        CamCon_calc_rope(ccon);
    }
    if (ccon->flag & 0x2) {
        CamCon_calc_crane(ccon);
    }
    if (ccon->flag & 0x8) {
        CamCon_calc_rod(ccon);
    }

    if (ccon->flag & 0xE) {
        CamCon_complement_pos(ccon);
        ccon->now.viewangle += (ccon->toGo.viewangle - ccon->now.viewangle) * 0.006f;
    }

    if (ccon->flag & 0x1) {
        CamCon_calc_ang(ccon);
    }
}

/*
================
CamCon_update

Hands the result over to the camera that CamCon_create() got
================
*/
void CamCon_update(StCamCon *ccon)
{
    *ccon->set_camera = ccon->now;
}
