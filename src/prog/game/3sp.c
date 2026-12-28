// 3sp.c -- effects of a car's special tricks: smoke in the colours of a flag, fireworks, balloons, pigeons and steam, and the smoke of a broken car

#include "common.h"
#include "baselib/sysv/sg.h"

typedef struct tagStEvLSDisp {
    StEveEnv eve;                                   // 0x0
    StSprt3D spr;                                   // 0x10
    int timer;                                      // 0xB0
    int life;                                       // 0xB4
    int grp;                                        // 0xB8
    int pic;                                        // 0xBC
    float speed;                                    // 0xC0
    float ang;                                      // 0xC4
    float sita;                                     // 0xC8
    float scale;                                    // 0xCC
    int rt;                                         // 0xD0
} StEvLSDisp;    // 0xE0 bytes

void EvBreakSmokeDisp(StEvLSDisp *ev);

// the bands of smoke
StFlagColor col_tbl[3] = {
    {    // the American flag
        {
            { 128 },
            { 0, 0, 128 },
            { 128, 128, 128 },
            { 128, 128, 128 },
            { 0, 0, 128 },
            { 128 }
        }
    },
    {    // the French flag
        {
            { 128, 128, 128 },
            { 128, 128, 128 },
            { 0, 0, 128 },
            { 128 },
            { 0, 0, 128 },
            { 128 }
        }
    },
    {    // the Italian flag
        {
            { 128, 128, 128 },
            { 128, 128, 128 },
            { 0, 96 },
            { 128 },
            { 0, 96 },
            { 128 }
        }
    }
};
static int bctime = 0;

/*
================
ReqBreakSmoke

Spawns one dark smoke puff from a damaged car in one of four directions around the car's heading
================
*/
void ReqBreakSmoke(int grp, int pic, StCAROBJ *ucar, int type)
{
    StEvLSDisp *ev;
    StVector3 pos;
    float front_ang;
    float ang_rand;
    float *vec3;

    front_ang = GetMukiAngleOfCarobj(ucar);
    vec3 = (float *) GetModelPositionOfCarobj(ucar);

    if (gPause) {
        return;
    }

    ev = (StEvLSDisp *) Event_request(sizeof(StEvLSDisp), EvBreakSmokeDisp, 0x8000);
    if (ev) {
        ev->life = 270 - rand() % 90;
        ev->timer = 0;
        ev->pic = pic;
        ev->grp = grp;

        ang_rand = rand() * (1.0f / RAND_MAX) * (PI / 4.0f);
        if (rand() & 1) {
            ang_rand = -ang_rand;
        }
        ang_rand += front_ang;
        ev->speed = 1.8f;

        switch (type) {
        case 0:
            ev->speed = 2.6f;
            break;
        case 1:
            ev->speed = 2.8f;
            ang_rand += PI;
            if (ang_rand > PI) {
                ang_rand -= PI * 2.0f;
            }
            break;
        case 2:
            ang_rand += PI / 2.0f;
            break;
        case 3:
            ang_rand -= PI / 2.0f;
            break;
        }

        ev->ang = ang_rand;
        ev->scale = 60.0f;
        if ((bctime & 3) == 3) {
            Sprt3D_init(&ev->spr, grp, pic, &pos, 500.0f, 2);
        } else {
            Sprt3D_init(&ev->spr, grp, pic, &pos, 500.0f, 4);
        }
        Sprite_setRGBA(&ev->spr.sprite, 64, 64, 64, 16);
        ev->spr.pos.x = vec3[0] * 100.0f;
        ev->spr.pos.y = 0.0f;
        ev->spr.pos.z = vec3[2] * 100.0f;
        ev->sita = 0.0f;
        ev->spr.xyw.y *= 0.23f;
    }
}

/*
================
BreakCarSmoke

Periodically emits breakdown smoke puffs from a damaged car while the game is not paused
================
*/
void BreakCarSmoke(StCAROBJ *ucar)
{
    if (gPause) {
        return;
    }
    bctime++;
    if ((bctime & 0x10) == 0) {
        return;
    }
    if ((bctime & 2) == 0) {
        return;
    }
    ReqBreakSmoke(128, 9, ucar, rand() & 3);

    return;
}

/*
================
EvLowSmokeDisp

Updates and draws one coloured flag-smoke plume each frame until its lifetime runs out
================
*/
void EvLowSmokeDisp(StEvTSDisp *ev)
{
    int alpha;

    if (!gPause) {
        ev->timer++;
        if (ev->timer >= ev->timeup) {
            ev->eve.flag = 0;
            return;
        }
        alpha = 32;
        if (ev->timer > 30) {
            ev->speed -= 0.025f;
            if (ev->spr.pos.y < -5.0f) {
                ev->spr.pos.y += 0.92f;
            }
        }
        if (ev->timeup - ev->timer < 45) {
            ev->spr.pos.y -= 0.04f;
            ev->scale += 7.5f;
            ev->speed *= 0.997f;
            alpha = alpha * (ev->timeup - ev->timer) / 40;
        }
        ev->sita += 0.07f;
        if (ev->sita > PI) {
            ev->sita -= PI * 2.0f;
        }
        ev->scale += 0.25f;
        ev->spr.rate = sinf(ev->sita) * 10.0f + ev->scale;
        if (ev->spr.xyw.y < 64.0f) {
            ev->spr.xyw.y += 1.0f;
        }
        ev->spr.pos.x += ev->speed * sinf(ev->ang);
        ev->spr.pos.z += ev->speed * cosf(ev->ang);
        Sprite_setAlpha(&ev->spr.sprite, alpha);
    }
    Sprt3D_entry(&ev->spr);
}

/*
================
ReqLowSmoke

Spawns one coloured flag-smoke plume every fourth frame at the given ground position and angle.
Returns the new event, or NULL when paused, in the frames between, or without memory for it.
================
*/
StEvTSDisp *ReqLowSmoke(int grp, int pic, float xx, float zz, float ang, StFlagColor *fcol, int rt)
{
    StEvTSDisp *ev;
    StVector3 pos = { -200.0f, -30.0f, -200.0f };
    float rt_tbl[6] = { -6.7055225e-10f, -0.11f, 0.11f, -0.19f, 0.19f, 0.0f };

    if (gPause) {
        return NULL;
    }
    if ((pDefaultGC->fw.counter & 3) != 3) {
        return NULL;
    }

    ev = (StEvTSDisp *) Event_request(sizeof(StEvTSDisp), EvLowSmokeDisp, 0x8000);
    if (!ev) {
        return NULL;
    }

    ev->timer = 0;
    ev->timeup = 240 - rand() % 170;
    ev->pic = pic;
    ev->grp = grp;
    ev->ang = ang + rt_tbl[rt];
    ev->speed = 4.0f;
    ev->scale = 230.0f;
    Sprt3D_init(&ev->spr, grp, pic, &pos, 500.0f, 2);
    Sprite_setRGBA(&ev->spr.sprite, fcol->col[rt][0], fcol->col[rt][1], fcol->col[rt][2], 64);
    ev->spr.pos.x = xx;
    ev->spr.pos.y = -39.0f;
    ev->spr.pos.z = zz;
    ev->sita = 0.0f;
    ev->spr.xyw.x *= 1.8f;
    ev->spr.xyw.y = 0.0f;
    return ev;
}

/*
================
ReqBreath

Spawns the next colour band of a car's flag-smoke breath effect in front of the car
================
*/
void ReqBreath(StCAROBJ *ucar, int type)
{
    static int rt[2];
    float *vec1;
    float *vec2;
    StVector4 pos;
    float *vec3;

    vec1 = (float *) GetEdgePositionOfCarobj(ucar, 4);
    vec2 = (float *) GetEdgePositionOfCarobj(ucar, 5);
    vec3 = (float *) GetModelPositionOfCarobj(ucar);

    if (!gPause) {
        rt[ucar->ObjectNum]++;
        if (rt[ucar->ObjectNum] >= 5) {
            rt[ucar->ObjectNum] = 0;
        }
        pos.x = (vec1[0] + vec2[0]) * 0.5f;
        pos.z = (vec1[2] + vec2[2]) * 0.5f;
        pos.x = (pos.x + vec3[0]) * 50.0f;
        pos.z = (pos.z + vec3[2]) * 50.0f;
        ReqLowSmoke(128, 9, pos.x, pos.z, GetMukiAngleOfCarobj(ucar), &col_tbl[type], rt[ucar->ObjectNum]);
    }
}

/*
================
ReqDragonR

Launches a dragon firework ahead of the car along the given yaw angle and speed
================
*/
void ReqDragonR(StCAROBJ *ucar, float rr, float spd)
{
    float front_ang;
    float *vec3;
    float xx;
    float zz;

    front_ang = GetMukiAngleOfCarobj(ucar);
    vec3 = (float *) GetModelPositionOfCarobj(ucar);

    if (gPause) {
        return;
    }

    xx = -sinf(front_ang) * 220.0f;
    zz = -cosf(front_ang) * 220.0f;
    ReqDragonLauncher(xx + vec3[0] * 100.0f, vec3[1] * 100.0f - 40.0f, zz + vec3[2] * 100.0f, PI / 3.0f, rr, spd, 1);
}

/*
================
EvWazaEnd

Terminates a special-trick controller event
================
*/
void EvWazaEnd(StEvWazaCtrl *ev)
{
    ev->eve.flag = 0;
}

/*
================
EvWazaCtrl

Runs an active special-trick effect each frame according to its type until its timer expires
================
*/
void EvWazaCtrl(StEvWazaCtrl *ev)
{
    float rr;

    if (gPause) {
        return;
    }

    switch (ev->type) {
    case 0:    // the French flag
        ReqBreath(ev->ucar, 1);
        break;
    case 1:    // the Italian flag
        ReqBreath(ev->ucar, 2);
        break;
    case 2:    // the American flag
        ReqBreath(ev->ucar, 0);
        break;
    case 3:    // fireworks
        if (pDefaultGC->fw.counter & 1) {
            rr = GetMukiAngleOfCarobj(ev->ucar);
            ReqDragonR(ev->ucar, rr + 0.5f, ev->spd);
            ReqDragonR(ev->ucar, rr - 0.5f, ev->spd);
            if (ev->spd < 18.0f) {
                ev->spd += 0.1;
            }
        }
        break;
    case 4:    // balloons
        ReqBaloon(ev->ucar, ev->timer);
        ev->timer = 0;
        break;
    case 5:    // pigeons
        ReqHato(ev->ucar, 0, ev->timer);
        ReqHato(ev->ucar, 1, ev->timer);
        ReqHato(ev->ucar, 2, ev->timer);
        ReqHato(ev->ucar, 3, ev->timer);
        ReqHato(ev->ucar, 4, ev->timer);
        ev->timer = 0;
        break;
    case 6:    // steam
        ReqSteamLauncher(ev->ucar, ev->timer);
        ev->timer = 0;
        break;
    case 7:    // a giant balloon
        ReqBigBaloon(ev->ucar, 0, ev->timer);
        ev->timer = 0;
        break;
    case 8:    // a manta ray
        ReqBigBaloon(ev->ucar, 1, ev->timer);
        ev->timer = 0;
        // BUG: no break, so the manta ray brings the panda along, for no time at all
    case 9:    // a panda
        ReqBigBaloon(ev->ucar, 2, ev->timer);
        ev->timer = 0;
        break;
    case 10:    // a clown
        ReqBigBaloon(ev->ucar, 3, ev->timer);
        ev->timer = 0;
        break;
    }
    ev->timer--;
    if (ev->timer <= 0) {
        ev->eve.exe = EvWazaEnd;
    }
}

/*
================
ReqWaza

Starts a special-trick controller event for a car with the given trick type and duration.
Returns the new event, or NULL without memory for it.
================
*/
StEvWazaCtrl *ReqWaza(StCAROBJ *ucar, int waza_type, int time)
{
    StEvWazaCtrl *ev;

    ev = (StEvWazaCtrl *) Event_request(sizeof(StEvWazaCtrl), EvWazaCtrl, 0x8000);
    if (ev) {
        ev->timer = time;
        ev->type = waza_type;
        ev->ucar = ucar;
        ev->spd = 10.0f;
        ev->rr = 0.0f;
    }
    return ev;
}

/*
================
EvBreakSmokeDisp

Updates and draws one breakdown smoke puff each frame until its lifetime runs out
================
*/
void EvBreakSmokeDisp(StEvLSDisp *ev)
{
    int alpha;

    if (!gPause) {
        ev->timer++;
        ev->life--;
        if (ev->life <= 0) {
            ev->eve.flag = 0;
            return;
        }
        alpha = 34;
        if (ev->life < 60) {
            ev->spr.pos.y -= 0.05f;
            ev->scale -= 6.25f;
            alpha = ev->life * alpha / 60;
        } else if (ev->timer < 50) {
            ev->speed += 0.03f;
            ev->scale += 6.0;
        } else {
            if (ev->spr.xyw.y < 64.0f) {
                ev->spr.xyw.y += 1.2f;
            }
            ev->spr.pos.y -= 1.52f;
            if (ev->speed > 0.05f) {
                ev->speed -= 0.05f;
            }
        }
        ev->scale += 0.45f;
        ev->spr.rate = ev->scale;
        ev->spr.pos.x += ev->speed * sinf(ev->ang);
        ev->spr.pos.z += ev->speed * cosf(ev->ang);
        Sprite_setAlpha(&ev->spr.sprite, alpha);
    }
    Sprt3D_entry(&ev->spr);
}

/*
================
EvBaloonEnd

Waits three frames before destroying a balloon or dry-ice 3D object and ending its event
================
*/
void EvBaloonEnd(StEvSpBaloon *ev)
{
    ev->timer++;
    if (ev->timer >= 3) {
        Obj3D_destroy(&ev->obj3d);
        ev->eve.flag = 0;
    }
}

/*
================
EvBaloon

Updates and draws one rising balloon each frame until the round ends or its lifetime expires
================
*/
void EvBaloon(StEvSpBaloon *ev)
{
    int rndx;
    float rr;

    if (gGameUp) {
        ev->eve.exe = EvBaloonEnd;
        return;
    }
    if (gPause) {
        return;
    }

    ev->timer++;
    if (ev->timer > 600) {
        ev->eve.exe = EvBaloonEnd;
        ev->timer = 0;
        return;
    }

    rndx = rand();
    if (rndx & 1) {
        ev->speed += 0.02f;
    } else if (rndx & 8) {
        ev->speed -= 0.005f;
    }
    if (ev->speed > 3.0f) {
        ev->speed = 3.0f;
    }

    if (rand() & 1) {
        rr = 0.06f;
    } else {
        rr = -0.045f;
    }
    if (ev->obj_id & 1) {
        rr = -rr;
    }
    ev->sita += rr;

    if (ev->scale < 4.0f) {
        ev->scale += 0.05f;
        ev->obj3d.pos.y -= 0.8f;
    }
    ev->obj3d.scale.x = ev->obj3d.scale.y = ev->obj3d.scale.z = ev->scale;
    ev->obj3d.pos.y -= 2.0f;
    ev->obj3d.pos.x += sinf(ev->sita) * ev->speed;
    ev->obj3d.pos.z += cosf(ev->sita) * ev->speed;

    Obj3D_calc3D(&ev->obj3d);
    if (!CameraViewClipCheck(&pDefaultGC->view_clip, (StVector4 *) Obj3D_getEntriWork(&ev->obj3d)->local_world[3], ev->obj3d.clip_max_r)) {
        return;
    }
    Vif1_entryDmaRef(Vif1_getDefNLight(), 13);
    Vif1_entryObj3D(&ev->obj3d);

    return;
}

/*
================
ReqBaloon1

Spawns one balloon of the given model index at the specified ground coordinates when not paused
================
*/
void ReqBaloon1(int id, float px, float pz)
{
    StEvSpBaloon *ev;

    if (gPause) {
        return;
    }

    ev = (StEvSpBaloon *) Event_request(sizeof(StEvSpBaloon), EvBaloon, 0x8000);
    if (!ev) {
        return;
    }

    ev->obj_id = id;
    Obj3D_copy_create(&ev->obj3d, &tSG_Waza.obj[id]);
    ev->obj3d.oya_obj = NULL;
    ev->scale = 0.1f;
    ev->obj3d.pos.x = px;
    ev->obj3d.pos.z = pz;
    ev->obj3d.pos.y = -20.0f + id * -12.0f;
    ev->timer = 0;
    ev->sita = rand() * (1.0f / RAND_MAX) * (PI * 2.0f);
    if (ev->sita > PI) {
        ev->sita -= PI;
    }
    ev->speed = rand() * (1.0f / RAND_MAX) * 1.5f;
}

/*
================
EvBaloonLauncher

Spawns balloons behind a car every ten frames while active until its duration expires
================
*/
void EvBaloonLauncher(StEvBaloonLauncher *ev)
{
    StVector4 pos;

    if (gPause) {
        return;
    }

    ev->timer++;
    if (ev->timer > ev->time_max) {
        ev->eve.flag = 0;
        return;
    }

    if (ev->timer % 10 == 0) {
        float *vec1 = (float *) GetEdgePositionOfCarobj(ev->ucar, 6);
        float *vec2 = (float *) GetEdgePositionOfCarobj(ev->ucar, 7);
        float *vec3 = (float *) GetModelPositionOfCarobj(ev->ucar);

        pos.x = (vec1[0] + vec2[0]) * 0.5f;
        pos.z = (vec1[2] + vec2[2]) * 0.5f;
        pos.x = pos.x * 70.0f + vec3[0] * 30.0f;
        pos.z = pos.z * 70.0f + vec3[2] * 30.0f;
        ReqBaloon1(ev->obj_id % 5, pos.x, pos.z);
        ev->obj_id++;
    }
}

/*
================
ReqBaloon

Starts a balloon launcher event for a car for the given duration when not paused
================
*/
void ReqBaloon(StCAROBJ *ucar, int timer)
{
    StEvBaloonLauncher *ev;

    if (gPause) {
        return;
    }

    ev = (StEvBaloonLauncher *) Event_request(sizeof(StEvBaloonLauncher), EvBaloonLauncher, 0x8000);
    if (!ev) {
        return;
    }

    ev->ucar = ucar;
    ev->timer = 0;
    ev->time_max = timer;
    ev->obj_id = 0;
}

/*
================
EvDryIce

Updates, fades and draws one dry-ice cloud each frame until the round ends or its lifetime expires
================
*/
void EvDryIce(StEvSpBaloon *ev)
{
    int rest;

    if (gPause) {
        return;
    }

    ev->timer++;
    if (gGameUp) {
        Obj3D_destroy(&ev->obj3d);
        ev->eve.flag = 0;
        return;
    }

    rest = ev->timer_max - ev->timer;
    if (rest < 30) {
        Obj3D_setFixVal(&ev->obj3d, rest * 2);
    }
    if (rest <= 0) {
        ev->eve.exe = EvBaloonEnd;
        ev->timer = 0;
        return;
    }

    ev->sita += 0.02f;
    if (ev->sita > PI) {
        ev->sita -= PI * 2.0f;
    }
    if (ev->scale < 2.0f) {
        ev->scale += 0.01f;
    }
    ev->obj3d.scale.x = ev->obj3d.scale.z = ev->scale;
    ev->obj3d.scale.y = ev->scale + sinf(ev->sita) * 0.4f;

    Obj3D_calc3D(&ev->obj3d);
    if (!CameraViewClipCheck(&pDefaultGC->view_clip, (StVector4 *) Obj3D_getEntriWork(&ev->obj3d)->local_world[3], ev->obj3d.clip_max_r)) {
        return;
    }
    if (ev->obj3d.tex1_id >= 0) {
        Image_vif1entry(Image_getImage(ev->obj3d.tex1_grp, ev->obj3d.tex1_id));
    }
    Vif1_entryDmaRef(Vif1_getDefNLight(), 13);
    Vif1_entryObj3D(&ev->obj3d);

    return;
}

/*
================
ReqDryIce1

Spawns one dry-ice cloud facing the car's heading at the specified ground coordinates when not paused
================
*/
void ReqDryIce1(StCAROBJ *ucar, float px, float pz)
{
    StEvSpBaloon *ev;
    float front_ang;
    StVector4 euler;

    front_ang = GetMukiAngleOfCarobj(ucar);

    if (gPause) {
        return;
    }

    ev = (StEvSpBaloon *) Event_request(sizeof(StEvSpBaloon), EvDryIce, 0x8000);
    if (!ev) {
        return;
    }

    ev->obj_id = 15;
    Obj3D_copy_create(&ev->obj3d, &tSG_Waza.obj[15]);
    ev->obj3d.oya_obj = NULL;
    ev->scale = 0.1f;
    ev->obj3d.pos.x = px;
    ev->obj3d.pos.z = pz;
    ev->obj3d.pos.y = -10.0f;
    ev->timer = 0;
    ev->sita = rand() * (1.0f / RAND_MAX) * (PI * 2.0f);
    euler.x = euler.z = 0.0f;
    euler.y = front_ang;
    ev->obj3d.qrot = qtFromEuler(euler);
    Obj3D_setFixVal(&ev->obj3d, 64);
    ev->timer_max = rand() % 50 + 60;
}

/*
================
EvDryIceLauncher

Spawns dry-ice clouds at a car's position every thirty frames while active until its duration expires
================
*/
void EvDryIceLauncher(StEvBaloonLauncher *ev)
{
    if (gPause) {
        return;
    }

    ev->timer++;
    if (ev->timer > ev->time_max) {
        ev->eve.flag = 0;
        return;
    }

    if (ev->timer % 30 == 0) {
        float *vec3 = (float *) GetModelPositionOfCarobj(ev->ucar);

        ReqDryIce1(ev->ucar, vec3[0] * 100.0f, vec3[2] * 100.0f);
        ev->obj_id++;
    }
}

/*
================
ReqDryIceLauncher

Starts a dry-ice cloud launcher event for a car for the given duration when not paused. Nothing in the game calls it.
================
*/
void ReqDryIceLauncher(StCAROBJ *ucar, int timer)
{
    StEvBaloonLauncher *ev;

    if (gPause) {
        return;
    }

    ev = (StEvBaloonLauncher *) Event_request(sizeof(StEvBaloonLauncher), EvDryIceLauncher, 0x8000);
    if (!ev) {
        return;
    }

    ev->ucar = ucar;
    ev->timer = 0;
    ev->time_max = timer;
    ev->obj_id = 0;
}

/*
================
EvSteamDispEnd

Terminates a steam puff display event
================
*/
void EvSteamDispEnd(StEvSteamDisp *ev)
{
    ev->eve.flag = 0;
}

/*
================
EvSteamDisp

Updates and draws one rising steam puff each frame, fading it and spawning confetti near the end of its lifetime
================
*/
void EvSteamDisp(StEvSteamDisp *ev)
{
    if (gPause) {
        Sprt3D_entry(&ev->spr);
        return;
    }

    ev->timer--;
    if (ev->timer <= 0) {
        ev->eve.exe = EvSteamDispEnd;
    }
    if (ev->timer < 10) {
        Sprite_setAlpha(&ev->spr.sprite, ev->timer * 4);
        ReqConfetti(&ev->spr.pos, 20);
        ev->speed.y *= 0.95;
    }
    ev->spr.rate += 17.0f;
    sceVu0AddVector(&ev->spr.pos.x, &ev->spr.pos.x, &ev->speed.x);
    Sprt3D_entry(&ev->spr);
}

/*
================
ReqSteam

Spawns one rising steam puff at the given position travelling roughly along the specified heading when not paused
================
*/
void ReqSteam(int grp, int tex, StVector4 *pos, float ang)
{
    StEvSteamDisp *ev;
    float sita;

    if (gPause) {
        return;
    }

    ev = (StEvSteamDisp *) Event_request(sizeof(StEvSteamDisp), EvSteamDisp, 0x8000);
    if (!ev) {
        return;
    }

    sita = rand() * (1.0f / RAND_MAX) * (PI * 2.0f);
    ev->timer = 32;
    Sprt3D_init(&ev->spr, grp, tex, (StVector3 *) pos, 420.0f, 8);
    Sprite_setRGBA(&ev->spr.sprite, 128, 128, 132, 40);
    ev->spr.pos = *pos;
    ev->speed.y = -11.5f;
    ev->speed.x = sinf(sita) * 0.5f + sinf(ang) * 7.0f;
    ev->speed.z = cosf(sita) * 0.5f + cosf(ang) * 7.0f;
    ev->spr.rate = 40.0f;
}

/*
================
EvSteamLauncher

Spawns steam puffs from a fixed launcher position every second frame while active until its duration expires
================
*/
void EvSteamLauncher(StEvSteamPnt *ev)
{
    if (gPause) {
        return;
    }

    ev->timer--;
    if (ev->timer < 0) {
        ev->eve.flag = 0;
        return;
    }
    if ((pDefaultGC->fw.counter & 1) == 0) {
        return;
    }
    ReqSteam(ev->grp, ev->pic, &ev->pos, ev->ang);

    return;
}

/*
================
ReqSteamLauncher

Starts a steam launcher event behind a car along its heading for the given duration when not paused
================
*/
void ReqSteamLauncher(StCAROBJ *ucar, int time)
{
    StEvSteamPnt *ev;
    StVector4 pos;
    float *vec1;
    float *vec2;
    float *vec3;
    float front_ang;

    vec1 = (float *) GetEdgePositionOfCarobj(ucar, 6);
    vec2 = (float *) GetEdgePositionOfCarobj(ucar, 7);
    vec3 = (float *) GetModelPositionOfCarobj(ucar);
    front_ang = GetMukiAngleOfCarobj(ucar);

    if (gPause) {
        return;
    }

    ev = (StEvSteamPnt *) Event_request(sizeof(StEvSteamPnt), EvSteamLauncher, 0x8000);
    if (!ev) {
        return;
    }

    ev->pic = 9;
    ev->grp = 128;
    ev->timer = time;
    ev->ang = front_ang;
    pos.x = (vec1[0] + vec2[0]) * 0.5f;
    pos.z = (vec1[2] + vec2[2]) * 0.5f;
    pos.x = pos.x * 70.0f + vec3[0] * 30.0f;
    pos.z = pos.z * 70.0f + vec3[2] * 30.0f;
    ev->pos.x = pos.x;
    ev->pos.y = -40.0f;
    ev->pos.z = pos.z;
    ev->pos.w = 1.0f;
}

/*
================
EvConfettiDispEnd

Terminates a confetti display event
================
*/
void EvConfettiDispEnd(StEvConfettiDisp *ev)
{
    ev->eve.flag = 0;
}

/*
================
EvConfettiDisp

Updates, animates and draws one falling piece of confetti each frame until it fades out near the ground
================
*/
void EvConfettiDisp(StEvConfettiDisp *ev)
{
    int rn;
    StVector4 rrv;
    int u;    // our name

    if (gPause) {
        Sprt3D_entry(&ev->spr);
        return;
    }

    if (ev->spr.pos.y > -3.0f) {
        ev->timer--;
        if (ev->timer < 0) {
            ev->eve.exe = EvConfettiDispEnd;
            return;
        }
        Sprite_setAlpha(&ev->spr.sprite, ev->timer * 60);
    }

    ev->anim++;
    u = ((ev->anim >> 1) & 3) * 32;
    Sprite_setUV(&ev->spr.sprite, u + 384, 448, u + 399, 463);
    rn = rand();
    if (rn & 2) {
        ev->rr += 0.5f;
        if (ev->rr > PI) {
            ev->rr -= PI * 2.0f;
        }
    }
    if (rn & 0x20) {
        ev->rr -= 0.4f;
        if (ev->rr < -PI) {
            ev->rr += PI * 2.0f;
        }
    }

    rrv.x = sinf(ev->rr);
    rrv.z = cosf(ev->rr);
    sceVu0ScaleVector(&rrv.x, &rrv.x, 1.4f);
    rrv.y = 1.3f;
    sceVu0AddVector(&ev->speed.x, &ev->speed.x, &rrv.x);
    sceVu0AddVector(&ev->spr.pos.x, &ev->spr.pos.x, &ev->speed.x);
    sceVu0ScaleVector(&ev->speed.x, &ev->speed.x, 0.5f);
    ev->spr.pos.w = 1.0f;
    Sprt3D_entry(&ev->spr);
}

/*
================
ReqConfetti

Spawns one coloured piece of confetti at the given position with the specified ground fade time when not paused
================
*/
void ReqConfetti(StVector4 *pos, int time)
{
    StEvConfettiDisp *ev;
    float sita;
    int rgb_tbl[12][3] = {
        { 96, 108, 108 },
        { 80, 108, 80 },
        { 96, 96, 108 },
        { 108, 96, 96 },
        { 108, 108, 96 },
        { 69, 108, 96 },
        { 108, 96, 64 },
        { 64, 108, 32 },
        { 96, 64, 108 },
        { 64, 32, 107 },
        { 108, 64, 96 },
        { 96, 64, 108 }
    };
    int col;    // our name

    if (gPause) {
        return;
    }
    if ((pDefaultGC->fw.counter & 3) == 3) {
        return;
    }

    ev = (StEvConfettiDisp *) Event_request(sizeof(StEvConfettiDisp), EvConfettiDisp, 0x8000);
    if (!ev) {
        return;
    }

    sita = rand() * (1.0f / RAND_MAX) * (PI * 2.0f);
    if (sita > PI) {
        sita -= PI * 2.0f;
    }

    ev->rr = rand() * (1.0f / RAND_MAX) * (PI * 2.0f);
    ev->timer = time;
    Sprt3D_init(&ev->spr, 128, 5, (StVector3 *) pos, 420.0f, 0);

    col = rand() % 12;
    Sprite_setRGBA(&ev->spr.sprite, rgb_tbl[col][0], rgb_tbl[col][1], rgb_tbl[col][2], 128);
    ev->spr.pos = *pos;
    ev->speed.y = 0.0f;
    ev->speed.x = sinf(sita) * 3.5f;
    ev->speed.z = cosf(sita) * 3.5f;
    ev->spr.rate = 3.0f;
}

/*
================
EvHatoDispEnd

Destroys a pigeon's animation and terminates its display event
================
*/
void EvHatoDispEnd(StEvHatoDisp *ev)
{
    MKF_destroy(&ev->mkf);
    ev->eve.flag = 0;
}

/*
================
EvHatoDisp

Updates one flying pigeon's position, orientation and wing animation each frame until the round ends or its timer expires.
The direction buttons of the first pad steer it.
================
*/
void EvHatoDisp(StEvHatoDisp *ev)
{
    StVector4 ans;
    StMatrix mat;
    StVector4 mv;
    StVector4 rot;

    if (gGameUp) {
        EvHatoDispEnd(ev);
        return;
    }
    if (gPause) {
        return;
    }

    ev->timer--;
    if (ev->timer < 0) {
        ev->eve.exe = EvHatoDispEnd;
        return;
    }

    if (ev->speed < 5.0f) {
        ev->speed += 0.07f;
    }
    mv.x = 0.0f;
    mv.y = 0.0f;
    mv.z = ev->speed;
    mv.w = 0.0f;

    if (pad1 & SCE_PADLleft) {
        ev->rot.y -= 0.01f;
        if (ev->rot.y < -PI) {
            ev->rot.y += PI * 2.0f;
        }
        ev->rot.z -= 0.04f;
    }
    if (pad1 & SCE_PADLright) {
        ev->rot.y += 0.01f;
        if (ev->rot.y > PI) {
            ev->rot.y -= PI * 2.0f;
        }
        ev->rot.z += 0.04f;
    }
    if (pad1 & SCE_PADLup) {
        ev->rot.x -= 0.01f;
        if (ev->rot.x < -PI) {
            ev->rot.x += PI * 2.0f;
        }
    }
    if (pad1 & SCE_PADLdown) {
        ev->rot.x += 0.01f;
        if (ev->rot.x > PI) {
            ev->rot.x -= PI * 2.0f;
        }
    }

    sceVu0UnitMatrix((sceVu0FVECTOR *) &mat);
    sceVu0RotMatrixX((sceVu0FVECTOR *) &mat, (sceVu0FVECTOR *) &mat, ev->rot.x);
    sceVu0RotMatrixY((sceVu0FVECTOR *) &mat, (sceVu0FVECTOR *) &mat, ev->rot.y);
    sceVu0RotMatrixZ((sceVu0FVECTOR *) &mat, (sceVu0FVECTOR *) &mat, ev->rot.z);
    sceVu0ApplyMatrix(&ans.x, (sceVu0FVECTOR *) &mat, &mv.x);
    tSG_Waza.obj[ev->obj_id].pos.x += ans.x;
    tSG_Waza.obj[ev->obj_id].pos.y += ans.y;
    tSG_Waza.obj[ev->obj_id].pos.z += ans.z;

    rot.x = 0.2f;
    rot.z = 0.0f;
    rot.w = 1.0f;
    rot.y = atan2f(ans.x, ans.z);
    tSG_Waza.obj[ev->obj_id].qrot = qtFromEuler(rot);
    SG_play_kf(&tSG_Waza, &ev->mkf, 9999999, 0);

    ev->rot.z *= 0.97f;
}

/*
================
ReqHato

Spawns one flying pigeon behind a car for the given pigeon index and duration when not paused
================
*/
void ReqHato(StCAROBJ *ucar, int id, int time)
{
    StEvHatoDisp *ev;
    float *vec1 = (float *) GetEdgePositionOfCarobj(ucar, 6);
    float *vec2 = (float *) GetEdgePositionOfCarobj(ucar, 7);
    float *vec3 = (float *) GetModelPositionOfCarobj(ucar);
    StVector4 pos;
    float id_r[5] = { -0.5f, -0.2f, 0.0f, 0.2f, -0.4f };
    float id_up[5] = { -0.1f, 0.1f, 0.0f, -0.1f, 0.1f };

    if (gPause) {
        return;
    }

    ev = (StEvHatoDisp *) Event_request(sizeof(StEvHatoDisp), EvHatoDisp, 0x8000);
    if (!ev) {
        return;
    }

    pos.x = (vec1[0] + vec2[0]) * 0.5f;
    pos.z = (vec1[2] + vec2[2]) * 0.5f;
    pos.x = pos.x * 90.0f + vec3[0] * 10.0f;
    pos.z = pos.z * 90.0f + vec3[2] * 10.0f;
    pos.y = -50.0f;
    ev->timer = time;
    ev->rot.x = id_up[id] + PI / 6.0f;
    ev->rot.y = GetMukiAngleOfCarobj(ucar) + PI * 0.3f + id_r[id];
    ev->rot.z = 0.0f;
    ev->speed = (id & 1) * 0.25f + 0.4f;
    MKF_init(&ev->mkf, SG_getAnimFile(&tSG_Waza, id));
    ev->obj_id = id + 5;
    tSG_Waza.obj[ev->obj_id].pos.x = pos.x;
    tSG_Waza.obj[ev->obj_id].pos.y = pos.y;
    tSG_Waza.obj[ev->obj_id].pos.z = pos.z;
}

/*
================
Waza_init

Moves the special-trick 3D objects below the ground so they stay hidden until spawned
================
*/
void Waza_init(void)
{
    tSG_Waza.obj[0].pos.y = 500.0f;
    tSG_Waza.obj[1].pos.y = 500.0f;
    tSG_Waza.obj[2].pos.y = 500.0f;
    tSG_Waza.obj[3].pos.y = 500.0f;
    tSG_Waza.obj[4].pos.y = 500.0f;

    tSG_Waza.obj[5].pos.y = 500.0f;
    tSG_Waza.obj[6].pos.y = 500.0f;
    tSG_Waza.obj[7].pos.y = 500.0f;
    tSG_Waza.obj[8].pos.y = 500.0f;
    tSG_Waza.obj[9].pos.y = 500.0f;
    tSG_Waza.obj[10].pos.y = 500.0f;
    tSG_Waza.obj[11].pos.y = 500.0f;
    tSG_Waza.obj[12].pos.y = 500.0f;
    tSG_Waza.obj[13].pos.y = 500.0f;
    tSG_Waza.obj[19].pos.y = 500.0f;
}

/*
================
EvBigBaloonDispEnd

Terminates a big-balloon display event
================
*/
void EvBigBaloonDispEnd(StEvBigBaloonDisp *ev)
{
    ev->eve.flag = 0;
}

/*
================
EvBigBaloonDisp

Updates a rising giant balloon's sway, tilt and growth each frame until the round ends or its timer expires
================
*/
void EvBigBaloonDisp(StEvBigBaloonDisp *ev)
{
    if (gGameUp) {
        EvBigBaloonDispEnd(ev);
        return;
    }
    if (gPause) {
        return;
    }

    ev->timer--;
    if (ev->timer < 0) {
        ev->eve.exe = EvBigBaloonDispEnd;
        return;
    }

    ev->time2++;
    if (ev->time2 > 180) {
        tSG_Waza.obj[ev->obj_id].pos.y -= 1.2f;
        ev->fcnt += 0.05f;
        if (ev->fcnt > PI) {
            ev->fcnt -= PI * 2.0f;
        }
        ev->rot.y += sinf(ev->fcnt) * PI * 0.005f;
        tSG_Waza.obj[ev->obj_id].pos.x += sinf(ev->rot.y) * 0.6f;
        tSG_Waza.obj[ev->obj_id].pos.z += cosf(ev->rot.y) * 0.6f;
    } else {
        tSG_Waza.obj[ev->obj_id].pos.y -= 0.5f;
        tSG_Waza.obj[ev->obj_id].pos.x += sinf(ev->rot.y) * 0.75f;
        tSG_Waza.obj[ev->obj_id].pos.z += cosf(ev->rot.y) * 0.75f;
    }

    ev->rot.x *= 0.99f;
    ev->rot.z *= 0.99f;
    tSG_Waza.obj[ev->obj_id].qrot = qtFromEuler(ev->rot);

    if (tSG_Waza.obj[ev->obj_id].scale.x < 7.5f) {
        tSG_Waza.obj[ev->obj_id].scale.x += 0.036499996f;
    }
    if (tSG_Waza.obj[ev->obj_id].scale.y < 7.5f) {
        tSG_Waza.obj[ev->obj_id].scale.y += 0.0175f;
    }
    if (tSG_Waza.obj[ev->obj_id].scale.z < 7.5f) {
        tSG_Waza.obj[ev->obj_id].scale.z += 0.020499997f;
    }
}

/*
================
ReqBigBaloon

Spawns a giant balloon behind a car for the given balloon index and duration when not paused
================
*/
void ReqBigBaloon(StCAROBJ *ucar, int id, int time)
{
    StEvBigBaloonDisp *ev;
    float *vec1 = (float *) GetEdgePositionOfCarobj(ucar, 6);
    float *vec2 = (float *) GetEdgePositionOfCarobj(ucar, 7);
    float *vec3 = (float *) GetModelPositionOfCarobj(ucar);
    StVector4 pos;

    if (gPause) {
        return;
    }

    ev = (StEvBigBaloonDisp *) Event_request(sizeof(StEvBigBaloonDisp), EvBigBaloonDisp, 0x8000);
    if (!ev) {
        return;
    }

    pos.x = (vec1[0] + vec2[0]) * 0.5f;
    pos.z = (vec1[2] + vec2[2]) * 0.5f;
    pos.x = pos.x * 90.0f + vec3[0] * 10.0f;
    pos.z = pos.z * 90.0f + vec3[2] * 10.0f;
    pos.y = -50.0f;
    ev->timer = time;
    ev->time2 = 0;
    ev->rot.x = -PI * 0.15f;
    ev->rot.y = GetMukiAngleOfCarobj(ucar);
    ev->rot.y += rand() * (1.0f / RAND_MAX) * (PI * 0.2f);
    ev->rot.z = PI / 2.0f;
    ev->obj_id = id + 10;
    tSG_Waza.obj[ev->obj_id].pos.x = pos.x;
    tSG_Waza.obj[ev->obj_id].pos.y = pos.y;
    tSG_Waza.obj[ev->obj_id].pos.z = pos.z;
    ev->mov_yrot = rand() * (1.0f / RAND_MAX) * (PI * 2.0f);
    tSG_Waza.obj[ev->obj_id].scale.x = 0.1f;
    tSG_Waza.obj[ev->obj_id].scale.y = 0.1f;
    tSG_Waza.obj[ev->obj_id].scale.z = 0.1f;
}
