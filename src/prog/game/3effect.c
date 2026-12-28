// 3effect.c -- effects: fire, smoke, sparks, fireworks, what the crowd does and throws, money, and the vibration of the pads

#include "common.h"

StVibeCtrl tVibe[2];
StObj3D *car_ctrl_obj[2][20];

/*
================
Efx_Car_init

Looks up the controllable parts of both cars so effects can track them
================
*/
void Efx_Car_init(StSG *car1, StSG *car2)
{
    imp_ctrl_obj_init(car1, car_ctrl_obj[0]);
    imp_ctrl_obj_init(car2, car_ctrl_obj[1]);
}

/*
================
Efx_getCarObjWorldPos

Returns the world position of one part of a player's car, obj_type being one of the OT_ constants
================
*/
StVector4 Efx_getCarObjWorldPos(int player, int obj_type)
{
    return Obj3D_getWorldPos(car_ctrl_obj[player][obj_type]);
}

/*
================
Efx_getCarObjFR

Returns the midpoint between a player's front tyres when obj_type is 0, or rear tyres otherwise
================
*/
StVector4 Efx_getCarObjFR(int player, int obj_type)
{
    StVector4 pos1;
    StVector4 pos2;
    StVector4 ans;
    int tire0;
    int tire1;

    if (obj_type != 0) {
        tire0 = OT_tire_rl;
        tire1 = OT_tire_rr;
    } else {
        tire0 = OT_tire_fl;
        tire1 = OT_tire_fr;
    }

    pos1 = Efx_getCarObjWorldPos(player, tire0);
    pos2 = Efx_getCarObjWorldPos(player, tire1);
    sceVu0InterVector(&ans.x, &pos1.x, &pos2.x, 0.5f);
    return ans;
}

/*
================
EvFireDisp

Advances one fire particle as it arcs and fades out, then queues its billboard sprite
================
*/
void EvFireDisp(StEvFireDisp *ev)
{
    if (!gPause) {
        ev->timer--;
        if (ev->timer <= 0) {
            ev->eve.flag = 0;
            return;
        }
        ev->speed += 0.4f;
        ev->spr.pos.x += ev->v3.x;
        ev->spr.pos.z += ev->v3.z;
        ev->spr.pos.y += ev->speed;
        Sprite_setAlpha(&ev->spr.sprite, ev->timer * 60 / 90);
    }
    Sprt3D_entry(&ev->spr);
}

/*
================
ReqFire

Spawns a rising fire particle at (xx, yy, zz) with a one-in-four chance. Nothing in the game calls it.
================
*/
void ReqFire(int grp, int pic, float xx, float yy, float zz)
{
    StEvFireDisp *ev;
    StVector3 pos = { 0.0f, -1.0f, 0.0f };
    float fff;

    if ((rand() & 3) != 3) {
        return;
    }

    ev = (StEvFireDisp *) Event_request(sizeof(StEvFireDisp), EvFireDisp, 0x8000);
    if (!ev) {
        return;
    }

    ev->timer = 90;
    ev->pic = pic;
    ev->grp = grp;
    ev->speed = -20.9f;
    ev->v3.y = yy;

    fff = rand() * (1.0f / RAND_MAX) * 3.0f;
    if (rand() & 1) {
        fff = -fff;
    }
    ev->v3.x = fff;

    fff = rand() * (1.0f / RAND_MAX) * 3.0f;
    if (rand() & 1) {
        fff = -fff;
    }
    ev->v3.z = fff;

    rand();    // its result isn't used

    Sprt3D_init(&ev->spr, grp, pic, &pos, 420.0f, 8);
    Sprite_setRGBA(&ev->spr.sprite, 64, 64, 64, 64);
    ev->spr.pos.x = xx;
    ev->spr.pos.y = yy;
    ev->spr.pos.z = zz;
}

/*
================
EvFlash

Pulses and spins one camera flash sprite in the crowd over half a sine cycle, then ends the event
================
*/
void EvFlash(StEvFireDisp *ev)
{
    if (!gPause) {
        if (ev->speed >= PI - 0.01f) {
            ev->eve.flag = 0;
            return;
        }
        ev->speed += PI / 6.0f;
        ev->spr.rate = sinf(ev->speed) * 1500.0f;
        ev->spr.qrot = qtFromEuler((StVector4) { 0.0f, 0.0f, ev->speed * 0.3f, 1.0f });
    }
    Sprt3D_entry(&ev->spr);
}

/*
================
ReqEvFlash

Creates a camera flash sprite event and returns it so the caller can set its position, or NULL without memory for it
================
*/
StEvFireDisp *ReqEvFlash(int grp, int pic)
{
    StEvFireDisp *ev;
    StVector3 pos;

    ev = (StEvFireDisp *) Event_request(sizeof(StEvFireDisp), EvFlash, 0x8000);
    if (!ev) {
        return ev;
    }
    ev->timer = 0;
    ev->pic = pic;
    ev->grp = grp;
    ev->speed = 0.0f;
    Sprt3D_init(&ev->spr, grp, pic, &pos, ev->speed, 0x108);
    Sprite_setRGBA(&ev->spr.sprite, 128, 128, 128, 64);
    return ev;
}

/*
================
EvFlashLauncher

Spawns a camera flash from a random high crowd position each frame for a duration scaled to the stage's audience count
================
*/
void EvFlashLauncher(StEvFireDisp *ev)
{
    int time_max;
    int audience;
    StEvFireDisp *evf;
    StVector3 pos;
    int cnt;

    audience = EfxStage_getNum(&tEfx, 0);
    if (gPause) {
        return;
    }
    if (audience > 0) {
        time_max = audience >> 2;
        if (time_max > 60) {
            time_max = 60;
        }
        ev->timer++;
        if (ev->timer > time_max) {
            ev->eve.flag = 0;
            return;
        }

        cnt = 0;
        while (1) {
            pos = EfxStage_getRandamPos(&tEfx, 0);
            if (pos.y < -200.0f) {
                break;
            }
            cnt++;
            if (cnt >= 6) {
                return;
            }
        }

        evf = ReqEvFlash(ev->grp, ev->pic);    // BUG: not tested for NULL
        pos.x *= 0.9f;
        pos.z *= 0.9f;
        evf->spr.pos.x = pos.x;
        evf->spr.pos.y = pos.y - 100.0f;
        evf->spr.pos.z = pos.z;
    }
}

/*
================
ReqFlashLauncher

Starts a crowd camera-flash launcher event when the stage has audience positions and the game is not paused
================
*/
void ReqFlashLauncher(int grp, int pic)
{
    StEvFireDisp *ev;

    if (EfxStage_getNum(&tEfx, 0) <= 0) {
        return;
    }
    if (gPause) {
        return;
    }

    ev = (StEvFireDisp *) Event_request(sizeof(StEvFireDisp), EvFlashLauncher, 0x8000);
    if (!ev) {
        return;
    }

    ev->timer = 0;
    ev->speed = 0.0f;
    ev->grp = grp;
    ev->pic = pic;
}

static StVector3 kaze = { 1.2f, 0.0f, 0.7f };

/*
================
EvSmokeDisp

Advances one rising smoke puff as it drifts in the wind, grows, and fades out, then queues its billboard sprite
================
*/
void EvSmokeDisp(StEvFireDisp *ev)
{
    if (!gPause) {
        ev->timer--;
        if (ev->timer <= 0) {
            ev->eve.flag = 0;
            return;
        }

        ev->spr.pos.y -= 2.97f;
        ev->spr.rate += 1.2f;
        ev->v3.x *= 0.9997f;
        ev->v3.z *= 0.9997f;
        ev->spr.pos.x += ev->v3.x;
        ev->spr.pos.z += ev->v3.z;

        ev->speed += 0.02f;
        if (ev->speed > PI * 2.0f) {
            ev->speed = 0.0f;
        }
        ev->spr.pos.x += kaze.x * sinf(ev->speed);
        ev->spr.pos.z += kaze.z * cosf(ev->speed);

        Sprite_setAlpha(&ev->spr.sprite, ev->timer * 40 / 310);
    }
    Sprt3D_entry(&ev->spr);
}

static float smoke_seed = 0.0f;

/*
================
ReqSmoke

Spawns a rising smoke puff at (xx, yy, zz) with a one-in-eight chance and steps the wind sway phase
================
*/
void ReqSmoke(int grp, int pic, float xx, float yy, float zz)
{
    StEvFireDisp *ev;
    StVector3 pos;
    float fff;

    if ((rand() & 7) != 7) {
        return;
    }

    smoke_seed += 0.01f;
    if (smoke_seed > PI * 2.0f) {
        smoke_seed = 0.0f;
    }

    ev = (StEvFireDisp *) Event_request(sizeof(StEvFireDisp), EvSmokeDisp, 0x8000);
    if (!ev) {
        return;
    }

    ev->timer = 310;
    ev->pic = pic;
    ev->grp = grp;
    ev->speed = smoke_seed;
    ev->v3.y = yy;

    fff = rand() * (1.0f / RAND_MAX);
    if (rand() & 1) {
        fff = -fff;
    }
    ev->v3.x = fff;

    fff = rand() * (1.0f / RAND_MAX);
    if (rand() & 1) {
        fff = -fff;
    }
    ev->v3.z = fff;

    Sprt3D_init(&ev->spr, grp, pic, &pos, 500.0f, 8);
    Sprite_setRGBA(&ev->spr.sprite, 64, 64, 64, 12);
    ev->spr.pos.x = xx;
    ev->spr.pos.y = yy;
    ev->spr.pos.z = zz;
}

/*
================
EvSparkLight

Expands and fades one spark glow sprite as it rises over 60 frames, then ends the event
================
*/
void EvSparkLight(StEvFireDisp *ev)
{
    if (!gPause) {
        ev->timer++;
        if (ev->timer > 60) {
            ev->eve.flag = 0;
            return;
        }
        ev->spr.rate += 0.25f;
        ev->spr.pos.y += 2.6f;
        Sprite_setAlpha(&ev->spr.sprite, 30 - (ev->timer >> 1));
        ev->spr.rate += 20.0f;
    }
    Sprt3D_entry(&ev->spr);
}

/*
================
ReqEvSparkLight

Creates a spark glow sprite event and returns it so the caller can set its position, or NULL without memory for it.
Nothing in the game calls it.
================
*/
StEvFireDisp *ReqEvSparkLight(int grp, int pic)
{
    StEvFireDisp *ev;
    StVector3 pos;

    ev = (StEvFireDisp *) Event_request(sizeof(StEvFireDisp), EvSparkLight, 0x8000);
    if (!ev) {
        return ev;
    }

    ev->timer = 0;
    Sprt3D_init(&ev->spr, grp, pic, &pos, 0.0f, 2);
    Sprite_setRGBA(&ev->spr.sprite, 128, 64, 0, 32);
    ev->spr.rate = 50.0f;
    return ev;
}

/*
================
EvSpark

Advances one falling spark particle and draws it as a screen-space streak between its current and trailing positions
================
*/
void EvSpark(StEvSparkDisp *ev)
{
    StVector4 r1;
    StVector4 r2;
    StVector4 n1;
    StVector4 n2;
    GsRegster reg_ret[2];
    int old;

    if (!gPause) {
        ev->timer--;
        if (ev->timer <= 0 || ev->pos.y > 30.0f) {
            ev->eve.flag = 0;
            return;
        }

        ev->cnt++;
        if (ev->cnt >= 4) {
            ev->cnt = 0;
        }
        ev->pos_old[ev->cnt] = ev->pos;

        ev->speed.y += 0.13f;
        ev->pos.x += ev->speed.x;
        ev->pos.y += ev->speed.y;
        ev->pos.z += ev->speed.z;
    }

    old = ev->cnt + 1;
    if (old >= 4) {
        old = 0;
    }

    sceVu0ApplyMatrix(&r1.x, pDefaultGC->screen.fm_cameraview, &ev->pos.x);
    if (r1.w < 10.0f) {
        return;
    }
    sceVu0DivVector(&r2.x, &r1.x, r1.w);
    if (sceVu0ClipScreen(&r2.x)) {
        return;
    }

    sceVu0FTOI4Vector((int *) reg_ret, &r2.x);
    ev->spr.xy[0].us16[0] = reg_ret[0].us16[0];
    ev->spr.xy[0].us16[1] = reg_ret[0].us16[2];
    ev->spr.xy[1].us16[0] = reg_ret[0].us16[0] + 12;
    ev->spr.xy[1].us16[1] = reg_ret[0].us16[2] + 12;
    ev->spr.xy[3].ui32[1] = ev->spr.xy[2].ui32[1] = ev->spr.xy[1].ui32[1] = ev->spr.xy[0].ui32[1] = reg_ret[1].ui32[0] >> 4;

    sceVu0ApplyMatrix(&n1.x, pDefaultGC->screen.fm_cameraview, &ev->pos_old[old].x);
    sceVu0DivVector(&n2.x, &n1.x, n1.w);
    sceVu0FTOI4Vector((int *) reg_ret, &n2.x);
    ev->spr.xy[2].us16[0] = reg_ret[0].us16[0];
    ev->spr.xy[2].us16[1] = reg_ret[0].us16[2];
    ev->spr.xy[3].us16[0] = reg_ret[0].us16[0] + 12;
    ev->spr.xy[3].us16[1] = reg_ret[0].us16[2] + 12;
    Sprite_entry(&ev->spr);
}

/*
================
ReqEvSpark

Creates one spark particle with a randomised launch direction, speed, lifetime, and warm gradient colour, returning NULL without memory for it.
The grp and pic parameters are unused; sparks are drawn untextured.
================
*/
StEvSparkDisp *ReqEvSpark(int grp, int pic, float rx, float ry)
{
    StEvSparkDisp *ev;
    float fff;
    int rr;
    int gg;
    StQuat qt;
    StVector4 vec;
    StMatrix mat;

    ev = (StEvSparkDisp *) Event_request(sizeof(StEvSparkDisp), EvSpark, 0x8000);
    if (!ev) {
        return ev;
    }

    fff = rand() * (1.0f / RAND_MAX) * 20.0f;
    ev->timer = (int) fff + 10;
    ev->cnt = 0;

    fff = rand() * (1.0f / RAND_MAX) * (PI / 12.0f);
    if (rand() & 1) {
        fff = -fff;
    }
    vec.x = rx + fff;

    fff = rand() * (1.0f / RAND_MAX) * (PI / 12.0f);
    if (rand() & 1) {
        fff = -fff;
    }
    vec.y = ry;
    vec.z = fff;

    qt = qtFromEuler(vec);
    mat = qtToMatrix(qt);

    vec.x = 0.0f;
    vec.y = 0.0f;
    fff = rand() * (1.0f / RAND_MAX) * 6.0f;
    vec.z = fff + 1.0f;
    sceVu0ApplyMatrix(&ev->speed.x, (sceVu0FVECTOR *) &mat, &vec.x);

    rr = rand() % 128 + 128;
    gg = rand() % 64 + 88;

    Sprite_initEz(&ev->spr, -1, -1, 8);
    Sprite_setVertCol(&ev->spr, rr, gg, 48, 128, 0);
    Sprite_setVertCol(&ev->spr, rr, gg, 48, 128, 1);
    Sprite_setVertCol(&ev->spr, rr / 2, gg / 3, 0, 128, 2);
    Sprite_setVertCol(&ev->spr, rr / 2, gg / 3, 0, 128, 3);
    return ev;
}

/*
================
EvSparkLauncher

Spawns one spark particle per frame from the launcher's stored position and angle for 20 frames, then ends the event
================
*/
void EvSparkLauncher(StEvSparkDisp *ev)
{
    StEvSparkDisp *evf;
    int ii;

    if (gPause) {
        return;
    }

    ev->timer++;
    if (ev->timer > 20) {
        ev->eve.flag = 0;
        return;
    }

    evf = ReqEvSpark(ev->grp, ev->pic, ev->speed.x, ev->speed.y);
    if (!evf) {
        return;
    }

    evf->pos.x = ev->pos_old[0].x;
    evf->pos.y = ev->pos_old[0].y;
    evf->pos.z = ev->pos_old[0].z;
    evf->pos.w = 1.0f;
    for (ii = 0; ii < 4; ii++) {
        evf->pos_old[ii] = evf->pos;
    }
}

/*
================
ReqSparkLauncher

Starts a spark-launcher event at (xx, yy, zz) aimed along angles (rx, ry) when the game is not paused
================
*/
void ReqSparkLauncher(float xx, float yy, float zz, float rx, float ry)
{
    StEvSparkDisp *ev;

    if (gPause) {
        return;
    }

    ev = (StEvSparkDisp *) Event_request(sizeof(StEvSparkDisp), EvSparkLauncher, 0x8000);
    if (!ev) {
        return;
    }

    ev->timer = 0;
    ev->pos_old[0].x = xx;
    ev->pos_old[0].y = yy;
    ev->pos_old[0].z = zz;
    ev->speed.x = rx;
    ev->speed.y = ry;
}

/*
================
EvBooing

Advances one crowd reaction sprite as it drifts, grows, and fades out, then queues it for drawing.
Cheer sprites (type 0) rise while booing sprites fall.
================
*/
void EvBooing(StEvBooing *ev)
{
    if (!gPause) {
        ev->timer--;
        if (ev->timer <= 0) {
            ev->eve.flag = 0;
            return;
        }

        ev->yt += PI / 30.0f;
        if (ev->type != 0) {
            ev->spr.pos.y += ev->speed.y * sinf(ev->yt);
            ev->spr.pos.y += 1.9f;
            ev->spr.pos.x += ev->speed.x;
            ev->spr.pos.z += ev->speed.z;
        } else {
            ev->spr.pos.y -= ev->speed.y + sinf(ev->yt);
            ev->spr.pos.y -= 0.7f;
            ev->spr.pos.x += ev->speed.x;
            ev->spr.pos.z += ev->speed.z;
        }

        ev->spr.rate += 1.4f;
        Sprite_setAlpha(&ev->spr.sprite, ev->timer * 128 / 120);
    }
    Sprt3D_entry(&ev->spr);
}

/*
================
ReqEvBooing

Creates a crowd cheer (type 0) or booing (non-zero) sprite event at a random audience position.
Returns the new event, or NULL without memory for it.
================
*/
StEvBooing *ReqEvBooing(int type)
{
    StEvBooing *ev;
    StVector3 pos;
    int msg;

    ev = (StEvBooing *) Event_request(sizeof(StEvBooing), EvBooing, 0x8000);
    if (!ev) {
        return ev;
    }

    ev->timer = 60;
    pos = EfxStage_getRandamPos(&tEfx, 0);
    pos.x *= 0.92f;
    pos.z *= 0.92f;
    ev->speed.x = -pos.x * 0.0045f;
    ev->speed.y = 0.7f;
    ev->speed.z = -pos.z * 0.0045f;
    if (type != 0) {
        ev->speed.x *= 0.75f;
        ev->speed.z *= 0.75f;
    }

    ev->yt = 0.0f;
    ev->type = type;
    msg = (rand() & 2) + type + 7;
    Sprt3D_init(&ev->spr, 128, 5, &pos, 20.0f, 2);
    PF_setMsgUV(&ev->spr.sprite, msg);
    Sprite_setRGBA(&ev->spr.sprite, 128, 128, 128, 64);

    ev->spr.xyw.x *= 2.0f;
    ev->spr.pos.x = pos.x;
    ev->spr.pos.y = pos.y - 50.0f;
    if (ev->type != 0) {
        ev->spr.pos.y -= 150.0f;
    }
    ev->spr.pos.z = pos.z;
    return ev;
}

/*
================
EvBooingLauncher

Spawns one crowd reaction sprite per frame for a duration scaled to the stage's audience count, then ends the event
================
*/
void EvBooingLauncher(StEvBooing *ev)
{
    int time_max;
    int audience;

    audience = EfxStage_getNum(&tEfx, 0);
    if (gPause) {
        return;
    }
    if (audience <= 0) {
        return;
    }

    time_max = audience >> 2;
    if (time_max > 20) {
        time_max = 20;
    }

    ev->timer++;
    if (ev->timer > time_max) {
        ev->eve.flag = 0;
        return;
    }

    ReqEvBooing(ev->type);
}

/*
================
ReqBooingLauncher

Starts a crowd cheer (type 0) or booing (non-zero) launcher when the stage has both audience and effect-object points and is not paused
================
*/
void ReqBooingLauncher(int type)
{
    StEvBooing *ev;

    if (gPause) {
        return;
    }
    if (EfxStage_getNum(&tEfx, 0) <= 0) {
        return;
    }
    if (EfxStage_getNum(&tEfx, 1) <= 0) {
        return;
    }

    ev = (StEvBooing *) Event_request(sizeof(StEvBooing), EvBooingLauncher, 0x8000);
    if (!ev) {
        return;
    }

    ev->timer = 0;
    ev->type = type;
}

int gomi_cnt = 0;

/*
================
EvGomiDestroy

Waits out the remaining frame delay before freeing a thrown trash object and its shadow and ending the event
================
*/
void EvGomiDestroy(StEvGomi *ev)
{
    ev->timer--;
    if (ev->timer > 0) {
        return;
    }

    Obj3D_destroy(&ev->obj);
    Obj3D_destroy(&ev->shadow);
    ev->eve.flag = 0;
    gomi_cnt--;
}

/*
================
EvGomiEnd

Fades out a thrown trash object before handing it off to EvGomiDestroy for cleanup
================
*/
void EvGomiEnd(StEvGomi *ev)
{
    if (gGameUp) {
        ev->timer = 2;
        ev->eve.exe = EvGomiDestroy;
        return;
    }

    if (!gPause) {
        ev->half -= 4;
        if (ev->half <= 4) {
            ev->timer = 2;
            ev->eve.exe = EvGomiDestroy;
            return;
        }
    }

    if (isDelay) {
        ev->timer = 2;
        ev->eve.exe = EvGomiDestroy;
        return;
    }

    Obj3D_calc3D(&ev->obj);
    if (CameraViewClipCheck(&pDefaultGC->view_clip, (StVector4 *) Obj3D_getEntriWork(&ev->obj)->local_world[3], ev->obj.clip_max_r)) {
        Obj3D_setFixVal(&ev->obj, ev->half);
        if (ev->obj.tex1_id >= 0) {
            Image_vif1entry(Image_getImage(ev->obj.tex1_grp, ev->obj.tex1_id));
        }
        Obj3D_setFixVal(&ev->shadow, ev->half >> 1);
        Vif1_entryDmaRef(Vif1_getDefNLight(), 13);
        Vif1_entryObj3D(&ev->obj);
    }

    return;
}

/*
================
EvGomi

Moves, bounces, and spins a thrown trash object and draws it with a drop shadow until its timer runs out or the stage ends
================
*/
void EvGomi(StEvGomi *ev)
{
    float fff;

    if (gGameUp) {
        ev->timer = 2;
        ev->eve.exe = EvGomiDestroy;
        return;
    }
    if (isDelay) {
        return;
    }

    if (!gPause) {
        ev->timer--;
        if (ev->timer <= 0) {
            ev->half = 127;
            ev->eve.exe = EvGomiEnd;
        }

        ev->speed.y += 0.9f;
        ev->obj.pos.x += ev->speed.x;
        ev->obj.pos.y += ev->speed.y;
        ev->obj.pos.z += ev->speed.z;
        if (ev->obj.pos.y > -8.0f) {
            ev->obj.pos.y = -8.0f;
            fff = rand() * (0.4f / RAND_MAX) * (PI / 12.0f) + 0.5f;
            ev->speed.x *= fff;
            fff = rand() * (0.4f / RAND_MAX) * (PI / 12.0f) + 0.5f;
            ev->speed.z *= fff;
            ev->speed.y *= -0.5f;
            ev->rot_spd = qtSlerp(ev->rot_spd, qtBase, 0.5f);
        }
        ev->obj.qrot = qtMultiply(ev->obj.qrot, ev->rot_spd);
        ev->obj.qrot = qtNormalize(ev->obj.qrot);
    }

    Obj3D_calc3D(&ev->obj);
    if (CameraViewClipCheck(&pDefaultGC->view_clip, (StVector4 *) Obj3D_getEntriWork(&ev->obj)->local_world[3], ev->obj.clip_max_r)) {
        if (ev->obj.tex1_id >= 0) {
            Image_vif1entry(Image_getImage(ev->obj.tex1_grp, ev->obj.tex1_id));
        }
        Vif1_entryDmaRef(Vif1_getDefNLight(), 13);
        Vif1_entryObj3D(&ev->obj);

        // the shadow on the ground
        {
            sceVu0FMATRIX mat;

            sceVu0DropShadowMatrix(mat, pDefaultGC->light.fvNLight[0], 0.0f, -1.0f, 0.0f, 0);
            sceVu0MulMatrix(Obj3D_getLocalWorldMatrix(&ev->shadow), mat, Obj3D_getLocalWorldMatrix(&ev->obj));
            Vif1_entryDmaRef(&tVifLtShadow, 13);
            Vif1_entryObj3D(&ev->shadow);
        }
    }
}

/*
================
ReqEvGomi

Spawns a piece of thrown trash with its shadow from a random audience position and gives it a randomised arc and spin.
Returns the new event, or NULL when the game is paused, ending, or has no rubbish to throw, or without memory for it.
================
*/
StEvGomi *ReqEvGomi(int type)
{
    StEvGomi *ev;
    int obj_id;
    StVector3 pos;
    StVector4 rot;
    float fff;

    obj_id = EfxStage_getRandamID(&tEfx, 1);
    if (gGameUp || gPause) {
        return NULL;
    }
    if (obj_id < 0) {
        return NULL;
    }

    ev = (StEvGomi *) Event_request(sizeof(StEvGomi), EvGomi, 0x8000);
    if (!ev) {
        return ev;
    }

    ev->timer = 180;
    ev->type = type;

    pos = EfxStage_getRandamPos(&tEfx, 0);
    Obj3D_copy_create(&ev->obj, &tEfx.sg_bg->obj[obj_id]);
    Obj3D_copy_create(&ev->shadow, &tEfx.sg_bg->obj[obj_id]);
    gomi_cnt++;
    Obj3D_setFixVal(&ev->shadow, 64);

    ev->obj.pos.x = pos.x;
    ev->obj.pos.y = pos.y - 160.0f;
    ev->obj.pos.z = pos.z;

    pos.x *= 0.01f;
    pos.z *= 0.01f;
    ev->speed.x = -pos.x;
    ev->speed.y = -21.0f;
    ev->speed.z = -pos.z;

    fff = rand() * (0.2f / RAND_MAX) * (PI / 12.0f);
    if (rand() & 1) {
        fff = -fff;
    }
    ev->speed.x *= fff + 1.0f;

    fff = rand() * (0.2f / RAND_MAX) * (PI / 12.0f);
    if (rand() & 1) {
        fff = -fff;
    }
    ev->speed.z *= fff + 1.0f;

    fff = rand() * (1.2f / RAND_MAX) * (PI / 12.0f);
    rot.x = fff;
    rot.y = 0.02f;
    fff = rand() * (3.2f / RAND_MAX) * (PI / 12.0f);
    rot.z = fff + 0.012f;

    qtFromEulerp(&ev->rot_spd, &rot);
    return ev;
}

static int gomi_lauch_cnt = 0;

/*
================
EvGomiLauncher

Throws one piece of trash from the crowd per frame for five frames, then ends the event
================
*/
void EvGomiLauncher(StEvGomi *ev)
{
    if (gPause) {
        return;
    }

    ev->timer++;
    if (ev->timer > 5) {
        ev->eve.flag = 0;
        gomi_lauch_cnt--;
        return;
    }

    ReqEvGomi(ev->type);
}

/*
================
ReqGomiLauncher

Starts a crowd trash-throwing launcher event when the stage has audience and trash-object points and the game is not paused
================
*/
void ReqGomiLauncher(int type)
{
    StEvGomi *ev;

    if (gPause) {
        return;
    }
    if (EfxStage_getNum(&tEfx, 0) <= 0) {
        return;
    }
    if (EfxStage_getNum(&tEfx, 1) <= 0) {
        return;
    }

    ev = (StEvGomi *) Event_request(sizeof(StEvGomi), EvGomiLauncher, 0x8000);
    if (!ev) {
        return;
    }

    ev->timer = 0;
    ev->type = type;
    gomi_lauch_cnt++;
}

/*
================
EvCoinAnimAdd

Waits until the score-addition timer is active, adds the event's points to the player's score, and ends the event
================
*/
void EvCoinAnimAdd(StEvMoney *ev)
{
    if (gPause) {
        return;
    }

    if (ev->player != 0) {
        if (tDispInfo.point_add_timer1 == 0) {
            return;
        }
        *tDispInfo.point2 += ev->money;
    } else {
        if (tDispInfo.point_add_timer2 == 0) {
            return;
        }
        *tDispInfo.point1 += ev->money;
    }

    ev->eve.flag = 0;
    ev->eve.exe = NULL;
}

/*
================
EvMoney

Floats a score pop-up upward above its world anchor until its timer expires, then hands it off to EvCoinAnimAdd.
Non-zero types flash a "MAX" label above the number.
================
*/
void EvMoney(StEvMoney *ev)
{
    StVector4 pos2;
    StVector4 pos;
    int xx;
    int yy;

    if (gGameUp) {
        ev->eve.flag = 0;
        return;
    }

    if (!gPause) {
        ev->timer--;
        if (ev->timer <= 0) {
            ev->eve.exe = EvCoinAnimAdd;
            return;
        }
        ev->posXYZ.y -= 1.5f;
    }

    sceVu0ApplyMatrix(&pos2.x, pDefaultGC->screen.fm_cameraview, &ev->posXYZ.x);
    if (pos2.w < 10.0f) {
        return;
    }
    if (pos2.w > 90000.0f) {
        return;
    }
    sceVu0DivVector(&pos.x, &pos2.x, pos2.w);
    if (sceVu0ClipScreen(&pos.x)) {
        return;
    }

    xx = (int) pos.x - 2048;
    yy = (int) pos.y - 2048;
    if (abs(xx) > 320) {
        return;
    }
    if (abs(yy) > 120) {
        return;
    }

    Fix_setZ(1000);
    Fix_selFont(128, 1);
    if (ev->type != 0) {
        if (ev->timer & 2) {
            Fix_setCol(128, 128, 128, ev->timer * 4);
        } else {
            Fix_setCol(128, 128, 0, ev->timer * 4);
        }
        Fix_print(xx - 24, yy - 12, "MAX");
        if (ev->timer & 1) {
            Fix_setCol(128, 32, 32, ev->timer * 4);
        } else {
            Fix_setCol(98, 64, 64, ev->timer * 4);
        }
    } else {
        Fix_setCol(32, 98, 24, ev->timer * 4);
    }
    Fix_print(xx, yy, "%d", ev->money);
    ev->pos2D.x = xx;
    ev->pos2D.y = yy;
    Fix_setZ(10);
}

int type_tbl[4] = { OT_tire_fl, OT_tire_fr, OT_tire_rl, OT_tire_rr };

/*
================
ReqMoney

Spawns a floating score pop-up at one of a player's four tyres
================
*/
void ReqMoney(int player, int tire, int money, int type)
{
    StEvMoney *ev;

    ev = (StEvMoney *) Event_request(sizeof(StEvMoney), EvMoney, 0x8000);
    if (!ev) {
        return;
    }

    ev->player = player;
    ev->money = money;
    ev->posXYZ = Efx_getCarObjWorldPos(player, type_tbl[tire]);
    ev->posXYZ.w = 1.0f;
    ev->timer = 45;
    ev->size = 8;
    ev->type = type;
}

/*
================
ReqBodyMoney

Spawns a floating score pop-up above the front or rear of a player's car
================
*/
void ReqBodyMoney(int player, int front_rear, int money)
{
    StEvMoney *ev;

    ev = (StEvMoney *) Event_request(sizeof(StEvMoney), EvMoney, 0x8000);
    if (!ev) {
        return;
    }

    ev->player = player;
    ev->money = money;
    ev->posXYZ = Efx_getCarObjFR(player, front_rear);
    ev->posXYZ.y -= 100.0f;
    ev->posXYZ.w = 1.0f;
    ev->timer = 45;
    ev->size = 8;
    ev->type = 0;
}

/*
================
EvSmokeLauncher

Spawns a rising smoke puff from a random stage smoke point on every odd frame while the game is not paused
================
*/
void EvSmokeLauncher(StEvSmokePnt *ev)
{
    int id;
    StVector4 v4;

    if (gPause) {
        return;
    }

    id = EfxStage_getRandamID(&tEfx, 2);
    if (id < 0) {
        return;
    }

    v4 = Obj3D_getWorldPos(&tEfx.sg_bg->obj[id]);
    if (pDefaultGC->fw.counter & 1) {
        ReqSmoke(ev->grp, ev->pic, v4.x, v4.y, v4.z);
    }
}

/*
================
ReqSmokeLauncher

Starts a stage smoke-puff launcher event when the stage has smoke points and the game is not paused
================
*/
void ReqSmokeLauncher(int grp, int pic)
{
    StEvSmokePnt *ev;

    if (gPause) {
        return;
    }
    if (EfxStage_getNum(&tEfx, 2) <= 0) {
        return;
    }

    ev = (StEvSmokePnt *) Event_request(sizeof(StEvSmokePnt), EvSmokeLauncher, 0x8000);
    if (!ev) {
        return;
    }

    ev->pic = pic;
    ev->grp = grp;
    ev->timer = 0;
}

/*
================
EvDragonSmoke

Advances one rising firework smoke puff as it expands, sways, and fades out over 80 frames, then queues its billboard sprite
================
*/
void EvDragonSmoke(StEvFireDisp *ev)
{
    if (!gPause) {
        ev->timer++;
        if (ev->timer > 80) {
            ev->eve.flag = 0;
            return;
        }
        ev->spr.rate += 15.0f;
        ev->spr.pos.y -= 1.5f;
        ev->speed += 0.05f;
        if (ev->speed > PI) {
            ev->speed -= PI * 2.0f;
        }
        ev->spr.pos.x += sinf(ev->speed) * 2.7f;
        ev->spr.pos.z += cosf(ev->speed) * 1.9f;
        Sprite_setAlpha(&ev->spr.sprite, 24 - (ev->timer >> 2));
    }
    Sprt3D_entry(&ev->spr);
}

/*
================
ReqEvDragonSmoke

Creates a firework smoke puff sprite event and returns it so the caller can set its position, or NULL without memory for it
================
*/
StEvFireDisp *ReqEvDragonSmoke(int grp, int pic)
{
    StEvFireDisp *ev;
    StVector3 pos;

    ev = (StEvFireDisp *) Event_request(sizeof(StEvFireDisp), EvDragonSmoke, 0x8000);
    if (!ev) {
        return ev;
    }

    ev->timer = 0;
    Sprt3D_init(&ev->spr, grp, pic, &pos, 0.0f, 2);
    Sprite_setRGBA(&ev->spr.sprite, 118, 108, 96, 32);
    ev->spr.rate = 5.0f;
    ev->speed = rand() * (1.0f / RAND_MAX) * PI;
    return ev;
}

/*
================
EvDragon

Advances one falling firework spark particle and draws it as a screen-space streak between its current and trailing positions
================
*/
void EvDragon(StEvDragonDisp *ev)
{
    StVector4 r1;
    StVector4 r2;
    StVector4 n1;
    StVector4 n2;
    GsRegster reg_ret[2];
    int old;

    if (!gPause) {
        ev->timer--;
        if (ev->timer <= 0 || ev->pos.y > 30.0f) {
            ev->eve.flag = 0;
            return;
        }

        ev->cnt++;
        if (ev->cnt >= 4) {
            ev->cnt = 0;
        }
        ev->pos_old[ev->cnt] = ev->pos;

        ev->speed.y += 0.73f;
        ev->pos.x += ev->speed.x;
        ev->pos.y += ev->speed.y;
        ev->pos.z += ev->speed.z;
    }

    old = ev->cnt + 1;
    if (old >= 4) {
        old = 0;
    }

    sceVu0ApplyMatrix(&r1.x, pDefaultGC->screen.fm_cameraview, &ev->pos.x);
    if (r1.w < 10.0f) {
        return;
    }
    sceVu0DivVector(&r2.x, &r1.x, r1.w);
    if (sceVu0ClipScreen(&r2.x)) {
        return;
    }
    if (fabsf(r2.x - 2048.0f) > 256.0f) {
        return;
    }
    if (fabsf(r2.y - 2048.0f) > 120.0f) {
        return;
    }

    sceVu0FTOI4Vector((int *) reg_ret, &r2.x);
    ev->spr.xy[0].us16[0] = reg_ret[0].us16[0];
    ev->spr.xy[0].us16[1] = reg_ret[0].us16[2];
    ev->spr.xy[1].us16[0] = reg_ret[0].us16[0] + 25;
    ev->spr.xy[1].us16[1] = reg_ret[0].us16[2] + 25;
    ev->spr.xy[3].ui32[1] = ev->spr.xy[2].ui32[1] = ev->spr.xy[1].ui32[1] = ev->spr.xy[0].ui32[1] = reg_ret[1].ui32[0] >> 4;

    sceVu0ApplyMatrix(&n1.x, pDefaultGC->screen.fm_cameraview, &ev->pos_old[old].x);
    sceVu0DivVector(&n2.x, &n1.x, n1.w);
    sceVu0FTOI4Vector((int *) reg_ret, &n2.x);
    ev->spr.xy[2].us16[0] = reg_ret[0].us16[0];
    ev->spr.xy[2].us16[1] = reg_ret[0].us16[2];
    ev->spr.xy[3].us16[0] = reg_ret[0].us16[0] + 12;
    ev->spr.xy[3].us16[1] = reg_ret[0].us16[2] + 12;
    Sprite_entry(&ev->spr);
}

/*
================
ReqEvDragon

Creates one firework spark particle with a randomised launch direction, speed, lifetime, and colour gradient, returning NULL without memory for it.
The grp and pic parameters are unused; sparks are drawn untextured.
================
*/
StEvDragonDisp *ReqEvDragon(int grp, int pic, float rx, float ry, float spd)
{
    StEvDragonDisp *ev;
    float fff;
    int rr;
    int gg;
    int bb;
    StQuat qt;
    StVector4 vec;
    StMatrix mat;

    ev = (StEvDragonDisp *) Event_request(sizeof(StEvDragonDisp), EvDragon, 0x8000);
    if (!ev) {
        return ev;
    }

    fff = rand() * (1.0f / RAND_MAX) * 20.0f;
    ev->timer = (int) fff + 45;
    ev->cnt = 0;

    fff = rand() * (0.4f / RAND_MAX) * (PI / 12.0f);
    if (rand() & 1) {
        fff = -fff;
    }
    vec.x = rx + fff;

    fff = rand() * (0.4f / RAND_MAX) * (PI / 12.0f);
    if (rand() & 1) {
        fff = -fff;
    }
    vec.y = ry;
    vec.z = fff;

    qt = qtFromEuler(vec);
    mat = qtToMatrix(qt);

    vec.x = 0.0f;
    vec.y = 0.0f;
    fff = rand() * (1.0f / RAND_MAX) * 6.0f;
    vec.z = spd + fff;
    sceVu0ApplyMatrix(&ev->speed.x, (sceVu0FVECTOR *) &mat, &vec.x);

    Sprite_initEz(&ev->spr, -1, -1, 8);
    if (ev->type != 0) {
        if (pDefaultGC->fw.counter & 1) {
            bb = rand() % 128 + 128;
            rr = rand() % 128 + 128;
            gg = rand() % 128 + 128;
        } else {
            bb = rand() % 128 + 128;
            rr = (bb + 143) & 0xFF;
            gg = (rr + 112) & 0xFF;
        }
        Sprite_setVertCol(&ev->spr, rr, gg, bb, 128, 0);
        Sprite_setVertCol(&ev->spr, rr, gg, bb, 128, 1);
        Sprite_setVertCol(&ev->spr, rr, gg, bb, 128, 2);
        Sprite_setVertCol(&ev->spr, rr, gg, bb, 128, 3);
    } else {
        if ((rand() & 7) != 7) {
            rr = rand() % 128 + 128;
            gg = rand() % 64 + 88;
            Sprite_setVertCol(&ev->spr, rr, gg, 48, 128, 0);
            Sprite_setVertCol(&ev->spr, rr, gg, 48, 128, 1);
            Sprite_setVertCol(&ev->spr, rr / 2, gg / 3, 0, 128, 2);
            Sprite_setVertCol(&ev->spr, rr / 2, gg / 3, 0, 128, 3);
        } else {
            bb = rand() % 128 + 128;
            rr = rand() % 128 + 128;
            gg = rand() % 128 + 128;
            Sprite_setVertCol(&ev->spr, rr, gg, bb, 128, 0);
            Sprite_setVertCol(&ev->spr, rr, gg, bb, 128, 1);
            Sprite_setVertCol(&ev->spr, 128, 128, 32, 128, 2);
            Sprite_setVertCol(&ev->spr, 128, 128, 32, 128, 3);
        }
    }
    return ev;
}

/*
================
EvDragonLauncher

Spawns firework sparks on odd frames over five frames from the launcher's stored position and angle.
With bit 3 of type it also spawns a smoke puff on some first frames.
================
*/
void EvDragonLauncher(StEvDragonDisp *ev)
{
    StEvDragonDisp *evf;
    StEvFireDisp *ev_sl;
    int ii;

    if (gPause) {
        return;
    }

    ev->timer++;
    if (ev->timer > 5) {
        ev->eve.flag = 0;
        return;
    }

    if ((pDefaultGC->fw.counter & 3) == 3) {
        if (ev->timer == 1 && (ev->type & 8)) {
            ev_sl = ReqEvDragonSmoke(128, 8);    // BUG: not tested for NULL
            ev_sl->spr.pos.x = ev->pos_old[0].x;
            ev_sl->spr.pos.y = ev->pos_old[0].y;
            ev_sl->spr.pos.z = ev->pos_old[0].z;
        }
    }

    if ((ev->timer & 1) == 0) {
        return;
    }

    evf = ReqEvDragon(ev->grp, ev->pic, ev->speed.x, ev->speed.y, ev->speed.z);
    if (!evf) {
        return;
    }

    evf->pos.x = ev->pos_old[0].x;
    evf->pos.y = ev->pos_old[0].y;
    evf->pos.z = ev->pos_old[0].z;
    evf->pos.w = 1.0f;
    evf->type = ev->type & 3;
    for (ii = 0; ii < 4; ii++) {
        evf->pos_old[ii] = evf->pos;
    }
}

static StEvDragonDisp *hop_rec_ev = NULL;

/*
================
ReqDragonLauncher

Starts a firework-launcher event at (xx, yy, zz) aimed along angles (rx, ry) with base speed spd when the game is not paused.
The lower two bits of type choose the colours, bit 3 adds smoke.
================
*/
void ReqDragonLauncher(float xx, float yy, float zz, float rx, float ry, float spd, int type)
{
    StEvDragonDisp *ev;

    if (gPause) {
        return;
    }

    ev = (StEvDragonDisp *) Event_request(sizeof(StEvDragonDisp), EvDragonLauncher, 0x8000);
    if (!ev) {
        return;
    }

    ev->timer = 0;
    ev->pos_old[0].x = xx;
    ev->pos_old[0].y = yy;
    ev->pos_old[0].z = zz;
    ev->speed.x = rx;
    ev->speed.y = ry;
    ev->speed.z = spd;
    ev->type = type;
}

/*
================
is_dragon_put_center

Returns 1 when the current stage allows a centre firework launcher, or 0 on the stages that omit it
================
*/
int is_dragon_put_center(void)
{
    if (TableInterface_CurrentArea() == 4) {
        if (TableInterface_CurrentStage() == 3) {
            return 0;
        }
        if (TableInterface_CurrentStage() == 2) {
            return 0;
        }
    }
    if (TableInterface_CurrentArea() == 5) {
        if (TableInterface_CurrentStage() == 2) {
            return 0;
        }
    }
    return 1;
}

/*
================
ReqDragon_Intro

Launches the intro fireworks from the left and right positions, and from the centre when the current stage allows it
================
*/
void ReqDragon_Intro(void)
{
    ReqDragonLauncher(950.0f, 15.0f, 950.0f, PI / 2.0f, 0.0f, 25.0f, 0);
    if (is_dragon_put_center()) {
        ReqDragonLauncher(0.0f, 15.0f, 950.0f, PI / 2.0f, 0.0f, 25.0f, 0);
    }
    ReqDragonLauncher(-950.0f, 15.0f, 950.0f, PI / 2.0f, 0.0f, 25.0f, 0);
}

/*
================
EvDragonLauncher_HopRecord

Fires a cycling firework burst across three horizontal positions for 220 frames when a hop record is set, ramping the launch speed up then back down
================
*/
void EvDragonLauncher_HopRecord(StEvDragonDisp *ev)
{
    float posx[3] = { 900.0f, 0.0f, -900.0f };
    int idx;    // our name

    if (gPause) {
        return;
    }

    ev->timer++;
    if (ev->timer > 220) {
        ev->eve.flag = 0;
        hop_rec_ev = NULL;
        return;
    }

    if (ev->timer < 80) {
        ev->speed.x += 0.4f;
    } else {
        ev->speed.x -= 0.2f;
    }

    idx = ev->timer % 3;
    ReqDragonLauncher(posx[idx], 15.0f, 950.0f, PI / 2.0f, 0.0f, ev->speed.x, 0);
}

/*
================
ReqDragon_HopRecord

Starts the hop-record firework launcher if one is not already active
================
*/
void ReqDragon_HopRecord(void)
{
    StEvDragonDisp *ev;

    if (hop_rec_ev) {
        return;
    }

    ev = (StEvDragonDisp *) Event_request(sizeof(StEvDragonDisp), EvDragonLauncher_HopRecord, 0x8000);
    hop_rec_ev = ev;
    if (!ev) {
        return;
    }

    ev->timer = 0;
    ev->speed.x = 1.0f;
}

/*
================
Dragon_init

Clears the active hop-record firework launcher pointer
================
*/
void Dragon_init(void)
{
    hop_rec_ev = NULL;
}

/*
================
Vibe_ctrl_init

Clears controller vibration state for both players
================
*/
void Vibe_ctrl_init(void)
{
    memset(tVibe, 0, sizeof(tVibe));
}

/*
================
Vibe_ctrl

Triggers or decays controller vibration for one player.
When pow exceeds 1.0f the vibration timer resets to 60 frames; otherwise the motor runs while the timer counts down and stops at zero.
================
*/
void Vibe_ctrl(int id, float pow)
{
    if (pow > 1.0f) {
        tVibe[id].bibe_timer = 60;
    }
    if (tVibe[id].bibe_timer > 0) {
        Pad_setAct(id, 0, 0, tVibe[id].bibe_timer * 4);
        tVibe[id].bibe_timer--;
        return;
    }
    Pad_setAct(id, 0, 0, 0);
}

typedef struct tagStEvLSDisp {
    StEveEnv eve;                                   // 0x0
    StSprt3D spr;                                   // 0x10
    int timer;                                      // 0xB0
    int grp;                                        // 0xB4
    int pic;                                        // 0xB8
    float speed;                                    // 0xBC
    float ang;                                      // 0xC0
    float sita;                                     // 0xC4
    float scale;                                    // 0xC8
    int rt;                                         // 0xCC
} StEvLSDisp;    // 0xD0 bytes

/*
================
EvTireSmokeDisp

Advances one tyre smoke puff as it drifts, expands, slows down, and fades out, then queues its billboard sprite
================
*/
void EvTireSmokeDisp(StEvLSDisp *ev)
{
    int alpha;

    if (!gPause) {
        ev->timer--;
        if (ev->timer <= 0) {
            ev->eve.flag = 0;
            return;
        }

        alpha = 40;
        if (ev->timer < 40) {
            ev->spr.pos.y -= 0.05f;
            ev->scale += 5.25f;
            alpha = ev->timer * alpha / 40;
        }

        ev->scale += 1.45f;
        ev->spr.rate = ev->scale;

        ev->speed -= 0.005f;
        ev->spr.pos.x += ev->speed * sinf(ev->ang);
        ev->spr.pos.z += ev->speed * cosf(ev->ang);

        Sprite_setAlpha(&ev->spr.sprite, alpha);
    }
    Sprt3D_entry(&ev->spr);
}

/*
================
ReqTireSmoke

Spawns one tyre smoke puff at the given corner of a car, angled outward from the car's heading with a slight random spread
================
*/
void ReqTireSmoke(int grp, int pic, StCAROBJ *ucar, int tire)
{
    StEvLSDisp *ev;
    StVector3 pos;
    float front_ang = GetMukiAngleOfCarobj(ucar);
    float ang_ofs[2] = { -PI / 2.0f, PI / 2.0f };
    float *tpos;
    float ang_rand;

    if (gGameUp) {
        return;
    }
    if (gPause) {
        return;
    }

    tpos = (float *) GetEdgePositionOfCarobj(ucar, tire);
    ev = (StEvLSDisp *) Event_request(sizeof(StEvLSDisp), EvTireSmokeDisp, 0x8000);
    if (!ev) {
        return;
    }

    ev->timer = 120 - rand() % 50;
    ev->pic = pic;
    ev->grp = grp;

    ang_rand = rand() * (1.0f / RAND_MAX) * 0.6f;
    if (rand() & 1) {
        ang_rand = -ang_rand;
    }
    ev->ang = front_ang - ang_ofs[tire & 1] + ang_rand;
    ev->speed = 1.0f;
    ev->scale = 60.0f;

    Sprt3D_init(&ev->spr, grp, pic, &pos, 500.0f, 2);
    Sprite_setRGBA(&ev->spr.sprite, 96, 96, 76, 64);
    ev->spr.pos.x = tpos[0] * 100.0f;
    ev->spr.pos.y = 0.0f;
    ev->spr.pos.z = tpos[2] * 100.0f;
    ev->sita = 0.0f;
    ev->spr.xyw.x *= 1.8f;
}

/*
================
TireSmokeCtrl

Spawns tyre smoke at any of a car's four corners that hits the ground hard enough while the game is not paused
================
*/
void TireSmokeCtrl(StCAROBJ *ucar)
{
    float pow;    // our name

    if (gPause) {
        return;
    }

    pow = GetBumpSpeedOfCarobj(ucar, 0);
    if (pow > 2.0f) {
        ReqTireSmoke(128, 8, ucar, 0);
    }

    pow = GetBumpSpeedOfCarobj(ucar, 1);
    if (pow > 2.0f) {
        ReqTireSmoke(128, 8, ucar, 1);
    }

    pow = GetBumpSpeedOfCarobj(ucar, 2);
    if (pow > 2.0f) {
        ReqTireSmoke(128, 8, ucar, 2);
    }

    pow = GetBumpSpeedOfCarobj(ucar, 3);
    if (pow > 2.0f) {
        ReqTireSmoke(128, 8, ucar, 3);
    }

    return;
}

/*
================
HopVibeCtrl

Drives controller vibration for a player-controlled car from the landing impacts of its four corners when vibration is enabled
================
*/
void HopVibeCtrl(StCAROBJ *ucar)
{
    float pow;
    float pow_t;

    pow_t = 0.0f;
    pow = GetBumpSpeedOfCarobj(ucar, 0);
    if (pow > 2.0f) {
        pow_t += pow;
    }

    pow = GetBumpSpeedOfCarobj(ucar, 1);
    if (pow > 2.0f) {
        pow_t += pow;
    }

    pow = GetBumpSpeedOfCarobj(ucar, 2);
    if (pow > 2.0f) {
        pow_t += pow;
    }

    pow = GetBumpSpeedOfCarobj(ucar, 3);
    if (pow > 2.0f) {
        pow_t += pow;
    }

    if (!tTitleSaveGame.config.useVibe) {
        return;
    }
    if (TableInterface_IsCPU(ucar->ObjectNum)) {
        return;
    }
    Vibe_ctrl(ucar->ObjectNum, pow_t);
}
