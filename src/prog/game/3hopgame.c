// 3hopgame.c -- the hopping game: cars, crowd, camera, effects and game loop

// The original's file had no prototype for loading_all_destory()
#define loading_all_destory Sharedloading_all_destory
#include "common.h"
#undef loading_all_destory

static void Cars_init(void);
static void Cars_ex(StCAROBJ *Car, int mode);
static void Cars_nyuujyou(void);
static void Cars_shoteiichi(void);
static void hop_param_init(void);
static void hopgame_draw(void);

static float hi_old[2] = { 0.0f };
static float move_old[2] = { 0.0f };
int audience_mode = 0;
int audience_std_timer = 0;
void (*hopctlr_jump[])() = {
    cmn_fadein_wait, hopctlr_intro, hopctlr_start, hopctlr_play, hopctlr_end, cmn_fadeout_wait, hopctlr_adv_end
};
int adv_timer;
StImpara imp;
StImpara imp2;
static int obj_p1;
static int obj_p2;
StCAROBJ UCar1;
StCAROBJ UCar2;
StGameCtrl tGameCtrl;
StVector4 cam_mov_spd;
static int is_break[2];
static int is_empty[2];

/*
================
Cars_init

Sets up both cars' physics objects with their models, parameters, starting positions and entrance autopilot paths
================
*/
static void Cars_init(void)
{
    int car1ID = TableInterface_CarID(0);
    int car2ID = TableInterface_CarID(1);

    reset_carobj();

    memset(&UCar1, 0, sizeof(StCAROBJ));
    SetFlagOfCarobj(&UCar1, 0);
    SetSgOfCarobj(&UCar1, &tSG_Car);
    SetParameterTableOfCarobj(&UCar1, GetCarParTable(car1ID));
    init_carobj(&UCar1, 100.0f, 0.0f, 0.0f);
    SetCarModelParameter(&UCar1);
    ChangeCarobj_EntryParameter(&UCar1);
    InitialAutopilotCarobj(&UCar1, tEfx.sg_bg, 0, obj_p1);

    memset(&UCar2, 0, sizeof(StCAROBJ));
    SetFlagOfCarobj(&UCar2, 0);
    SetSgOfCarobj(&UCar2, &tSG_Car2);
    SetParameterTableOfCarobj(&UCar2, GetCarParTable(car2ID));
    init_carobj(&UCar2, -100.0f, 0.0f, 0.0f);
    SetCarModelParameter(&UCar2);
    ChangeCarobj_EntryParameter(&UCar1);    // BUG: UCar1 once more instead of UCar2
    InitialAutopilotCarobj(&UCar2, tEfx.sg_bg, 0, obj_p2);
}

/*
================
Cars_ex

Updates a car's hopping battery power for the given mode (non-zero for a CPU car), steps its physics and updates its 3D model
================
*/
static void Cars_ex(StCAROBJ *Car, int mode)
{
    SetHopBatteryPowerOfCarobj(Car, mode);
    ex_carobj(Car);
    SetCarModelParameter(Car);
}

/*
================
Cars_nyuujyou

Advances both cars along their intro entrance autopilot paths
================
*/
static void Cars_nyuujyou(void)
{
    AutopilotCarobj(&UCar1);
    AutopilotCarobj(&UCar2);
}

/*
================
Cars_shoteiichi

Places both cars in their facing competition positions inside the arena's circular wall, resets their physics and ends autopilot
================
*/
static void Cars_shoteiichi(void)
{
    static StCIRCLEWALL WALL = { { 0.0f }, 4.5f };

    SetCircleWallHit(&UCar1, &WALL);
    SetYAngleOfCarobj(&UCar1, 165.0f * PI / 180.0f);
    SetPositionXZofCarobj(&UCar1, -2.0f, 0.0f);
    ChangeCarobj_UnlimitedParameter(&UCar1);
    ResetPowerOfCarobj(&UCar1);
    ExitAutopilotCarobj(&UCar1);

    SetCircleWallHit(&UCar2, &WALL);
    SetYAngleOfCarobj(&UCar2, 195.0f * PI / 180.0f);
    SetPositionXZofCarobj(&UCar2, 2.0f, 0.0f);
    ChangeCarobj_UnlimitedParameter(&UCar2);
    ResetPowerOfCarobj(&UCar2);
    ExitAutopilotCarobj(&UCar2);

    SetFixposHoseiOfCarobj(&UCar1);
    SetFixposHoseiOfCarobj(&UCar2);
}

/*
================
Cars_hopping

Steps CPU input for AI-controlled cars, applies pad controls to cars that are not broken, and resolves car-to-car hits
================
*/
void Cars_hopping(void)
{
    static StHITLIST HLIST = { 2, { &UCar1, &UCar2 } };

    if (TableInterface_IsCPU(1) | TableInterface_IsCPU(0)) {
        Bot_Think();
    }
    if (TableInterface_IsCPU(1)) {
        TableInterface_SetCPU(1, 1);
        pad2 = Bot_GetPad(1);
    }
    if (TableInterface_IsCPU(0)) {
        TableInterface_SetCPU(0, 1);
        pad1 = Bot_GetPad(0);
    }

    if (GameCarCtrl_GetCurrentDamage(0) < GameCarCtrl_GetMaxDamage(0)) {
        Hop_Ueda_PadCtrl(&UCar1, pad1);
    }
    if (GameCarCtrl_GetCurrentDamage(1) < GameCarCtrl_GetMaxDamage(1)) {
        Hop_Ueda_PadCtrl(&UCar2, pad2);
    }

    ExVsCarsHit(&HLIST);
}

/*
================
Audence_ctrl_init

Resets the crowd animation mode and its timer when not in training mode
================
*/
void Audence_ctrl_init(void)
{
    if (!tTitleSaveGame.training_flag) {
        audience_mode = 0;
        audience_std_timer = 0;
    }
}

/*
================
Audence_set

Sets the crowd animation mode and how many frames it lasts before returning to idle, when not in training mode
================
*/
void Audence_set(int mode, int time)
{
    if (!tTitleSaveGame.training_flag) {
        audience_mode = mode;
        audience_std_timer = time;
    }
}

/*
================
Audence_ctrl

Lets the crowd move at random, in its present mode, and sets the mode back when its time is over. In training there is no crowd.
================
*/
void Audence_ctrl(void)
{
    if (!tTitleSaveGame.training_flag) {
        if (audience_std_timer > 0) {
            audience_std_timer--;
            if (audience_std_timer == 0) {
                audience_mode = 0;
            }
        }
        EfxStage_randamAnim(&tEfx, audience_mode);
    }
}

/*
================
GetTireHi

Returns a player's current hop height in inches, averaged from tyres 0 and 1 of UCar1 (player 0) or UCar2 (non-zero)
================
*/
int GetTireHi(int player)
{
    int hi;

    if (player != 0) {
        hi = ((GetTireBottom2GroundLength(&UCar2, 0) * 100.0f + GetTireBottom2GroundLength(&UCar2, 1) * 100.0f) * 0.5f - 0.0f) / 2.53f;
    } else {
        hi = ((GetTireBottom2GroundLength(&UCar1, 0) * 100.0f + GetTireBottom2GroundLength(&UCar1, 1) * 100.0f) * 0.5f - 0.0f) / 2.53f;
    }

    return hi;
}

/*
================
intro_randam_effect

Every fourth frame, randomly triggers either a crowd cheer or thrown rubbish effect
================
*/
void intro_randam_effect(void)
{
    int rnd;    // our name

    if ((pDefaultGC->fw.counter & 3) != 3) {
        return;
    }

    rnd = rand() % 100;
    if (rnd > 95) {
        ReqBooingLauncher(0);
    } else if (rnd > 88) {
        ReqGomiLauncher(0);
    }
}

/*
================
hopctlr_intro

Runs the pre-match entrance sequence with intro fireworks, stage effects, crowd audio cues and autopilot car entry.
Advances to the next sub-mode when the intro animation ends, or immediately if skipped with Start or Circle, in training mode or in attract mode.
================
*/
void hopctlr_intro(void)
{
    StMKF *mkf;

    if ((trg1 & (SCE_PADstart | SCE_PADRright)) || (trg2 & (SCE_PADstart | SCE_PADRright))
            || tTitleSaveGame.training_flag || is_advertize()) {
        tSubWork.timer[0] = 0;
        tOrder.sub_mode++;
        EfxAnim_killEv(tEfx.sg_bg, 0);
        return;
    }

    ReqDragon_Intro();
    tSubWork.val[0] = 1;
    EfxStage_LauchStageEffect(&tEfx);

    mkf = EfxAnim_getMKF(tEfx.sg_bg, 0);
    if (mkf) {
        if (mkf->frame == 300) {
            RequestSndKansei(0x33F03);
        }
        if (mkf->frame == 600) {
            if (!tTitleSaveGame.training_flag) {
                MC_req(0x43F00);
            }
        }
    }

    Cars_nyuujyou();
    tSubWork.val[1] = 0;
    if (tSubWork.ff[0] > 0.0f) {
        tSubWork.ff[0] -= 0.05f;
    }

    if (!EfxAnim_isPlay(tEfx.sg_bg, 0)) {
        tOrder.sub_mode++;
        tSubWork.timer[0] = 0;
    }
}

/*
================
hopctlr_start

Initialises the match on its first frame, displays the pre-start and go prompts with announcer calls, and advances to gameplay after 180 frames
================
*/
void hopctlr_start(void)
{
    if (tSubWork.timer[0] == 0) {
        if (!tTitleSaveGame.training_flag) {
            EfxStage_ReqAnim(&tEfx, 1, 0, 30);
        }
        Audence_set(0, 0);
        if (!tTitleSaveGame.training_flag && !is_advertize()) {
            Cars_shoteiichi();
        }
        EnableSeOfCarobj(&UCar1);
        EnableSeOfCarobj(&UCar2);
        PlayGameStreamAuto();
    } else if (tSubWork.timer[0] < 120) {
        if (tSubWork.timer[0] == 10) {
            MC_req(0x83F06);
        }
        PF_Msg(0, -10, 0, 1.0f, 63);
    } else {
        PF_Msg(0, -10, 11, 1.0f, 63);
        if (tSubWork.timer[0] == 120) {
            MC_req(0x83F07);
        }
    }

    if (tSubWork.timer[0] > 180) {
        tSubWork.timer[0] = 0;
        tOrder.sub_mode++;
    }
    tSubWork.timer[0]++;
}

/*
================
hopctlr_end

Shows the finish prompt (unless a result status is already set) and hop HUD for 240 frames, then fades out to the next sub-mode
================
*/
void hopctlr_end(void)
{
    if (TableInterface_GetResultStatus() == 0) {
        PF_Msg(0, -10, 1, 1.0f, 63);
    }
    PF_HopDisp(&tDispInfo, 0);

    tSubWork.timer[0]++;
    if (tSubWork.timer[0] > 240) {
        tSubWork.timer[0] = 0;
        cmn_fadeOut_submode(tOrder.sub_mode + 1, tTitleSaveGame.game_after_return);
    }
}

/*
================
hop_camera_ctrl

Moves the camera toward the player who has just gained more points and fever, and changes its mode whenever that is the other one.
Does nothing during a pause.
================
*/
void hop_camera_ctrl(void)
{
    float val;

    if (gPause) {
        return;
    }

    val = tGameCtrl.point_add_p2 - tGameCtrl.point_add_p1;
    val += tGameCtrl.hop_fever2 - tGameCtrl.hop_fever1;

    tGameCtrl.hop_fever_total += tGameCtrl.hop_fever2 + tGameCtrl.hop_fever1;
    tGameCtrl.hop_fever1 = 0;
    tGameCtrl.hop_fever2 = 0;

    if (val > 0.0f) {
        if (tGameCtrl.adv_player == 0) {
            tGameCtrl.cam_mode ^= 2;
        }
        tGameCtrl.adv_player = 1;
        tGameCtrl.cam_p1_rate -= val * 0.005f;
        if (tGameCtrl.cam_p1_rate < 0.0f) {
            tGameCtrl.cam_p1_rate = 0.0f;
        }
    } else if (val < 0.0f) {
        if (tGameCtrl.adv_player != 0) {
            tGameCtrl.cam_mode ^= 2;
        }
        tGameCtrl.adv_player = 0;
        tGameCtrl.cam_p1_rate -= val * 0.005f;
        if (tGameCtrl.cam_p1_rate > 1.0f) {
            tGameCtrl.cam_p1_rate = 1.0f;
        }
    }

    tGameCtrl.cam_p1_rate_tmp -= (tGameCtrl.cam_p1_rate_tmp - tGameCtrl.cam_p1_rate) * 0.02f;
    HopCamera(tGameCtrl.cam_mode, tGameCtrl.cam_p1_rate_tmp);
}

/*
================
hop_effect_init

Clears the heights and speeds of the last frame, by which hop_effect_ctrl finds the top of a hop
================
*/
void hop_effect_init(void)
{
    move_old[0] = move_old[1] = hi_old[0] = 0.0f;    // BUG: hi_old[1] keeps the height from the last game
}

/*
================
hop_effect_ctrl

Watches each player's tyre height for hop peaks and triggers crowd cheers, stage effects, fireworks, booing or thrown rubbish accordingly.
Skips crowd reactions in training mode.
================
*/
void hop_effect_ctrl(void)
{
    int booing;
    float hi;
    float move;
    int booing_cool;

    booing_cool = 0;
    booing = 0;

    hi = GetTireHi(0);
    move = hi - hi_old[0];
    if (move_old[0] > 0.0f && move <= 0.0f && hi > 0.5f) {
        if ((int) hi < tGameCtrl.hop_hi_p1 / 2) {
            booing = 1;
        } else if (tGameCtrl.hop_disp_timer1 != 0) {
            if (tGameCtrl.hop_hi_p1 > 10) {
                booing_cool = 1;
            }
            if (tGameCtrl.hop_hi_p1 > 20) {
                booing_cool = 2;
                EfxStage_LauchStageEffect(&tEfx);
            }
        }
    }
    move_old[0] = hi - hi_old[0];
    hi_old[0] = hi;

    hi = GetTireHi(1);
    move = hi - hi_old[1];
    if (move_old[1] > 0.0f && move <= 0.0f && hi > 0.5f) {
        if ((int) hi < tGameCtrl.hop_hi_p2 / 2) {
            booing = 1;
        } else if (tGameCtrl.hop_disp_timer2 != 0) {
            if (tGameCtrl.hop_hi_p2 > 10) {
                booing_cool = 1;
            }
            if (tGameCtrl.hop_hi_p2 > 20) {
                booing_cool = 2;
                EfxStage_LauchStageEffect(&tEfx);
            }
        }
    }
    move_old[1] = hi - hi_old[1];
    hi_old[1] = hi;

    if (!tTitleSaveGame.training_flag) {
        if (booing_cool != 0) {
            ReqBooingLauncher(0);
            if (booing_cool >= 2) {
                RequestSndKansei(0x33F03);
            } else {
                RequestSndKansei(0x33F01);
            }
            MC_randamGood();
            Audence_set(1, 60);
            ReqDragon_HopRecord();
        } else if (booing) {
            ReqBooingLauncher(1);
            RequestSndKansei(0x33F03);
            MC_randamBad();
            ReqGomiLauncher(0);
            Audence_set(2, 60);
        }
    }
}

/*
================
hopctlr_play

Runs the main hopping match loop: handles pause or attract-mode exit, updates the HUD, cars, hop height records, fever, effects and match timer.
Ends the match when time runs out, the player exits from pause, or attract mode is interrupted.
================
*/
void hopctlr_play(void)
{
    int hi;

    if (is_advertize()) {
        adv_timer--;
        if ((trg1 | trg2) || adv_timer < 0) {
            TableInterface_SetResultStatus(1);
            tGameCtrl.mode_up = 1;
        }
    } else {
        if (pause_ctrl()) {
            MC_req(0x73F04);
            tGameCtrl.mode_up = 1;
        }
    }

    PF_HopDisp(&tDispInfo, 1);
    if (gPause) {
        return;
    }

    Cars_hopping();

    GameCarCtrl_CalcDamage(0, &UCar1);
    GameCarCtrl_CalcDamage(1, &UCar2);
    GameCarCtrl_CalcBattery(0);
    GameCarCtrl_CalcBattery(1);
    tDispInfo.battery1 = GameCarCtrl_GetCurrentBattery(0);
    tDispInfo.battery2 = GameCarCtrl_GetCurrentBattery(1);
    tDispInfo.damage1 = GameCarCtrl_GetCurrentDamage(0);
    tDispInfo.damage2 = GameCarCtrl_GetCurrentDamage(1);

    hop_effect_ctrl();
    hop_camera_ctrl();

    if (tGameCtrl.hop_disp_timer1 > 0) {
        tGameCtrl.hop_disp_timer1--;
    }
    tGameCtrl.point_add_p1 = 0;
    hi = GetTireHi(0);
    if (hi < 0) {
        hi = 0;
    }
    if (hi == tDispInfo.hop1_now) {
        tGameCtrl.hop_fever1 += hi >> 3;
    }
    tDispInfo.hop1_now = hi;
    if (hi > tGameCtrl.hop_hi_p1) {
        tGameCtrl.point_add_p1 = hi - tGameCtrl.hop_hi_p1;
        tGameCtrl.hop_hi_p1 = hi;
        tDispInfo.hop1 = hi;
        tGameCtrl.hop_disp_timer1 = 30;
    }

    if (tGameCtrl.hop_disp_timer2 > 0) {
        tGameCtrl.hop_disp_timer2--;
    }
    tGameCtrl.point_add_p2 = 0;
    hi = GetTireHi(1);
    if (hi < 0) {
        hi = 0;
    }
    if (hi == tDispInfo.hop2_now) {
        tGameCtrl.hop_fever2 += hi >> 3;
    }
    tDispInfo.hop2_now = hi;
    if (hi > tGameCtrl.hop_hi_p2) {
        tGameCtrl.point_add_p2 = hi - tGameCtrl.hop_hi_p2;
        tGameCtrl.hop_hi_p2 = hi;
        tDispInfo.hop2 = hi;
        tGameCtrl.hop_disp_timer2 = 30;
    }

    TireSmokeCtrl(&UCar1);
    TireSmokeCtrl(&UCar2);
    HopVibeCtrl(&UCar1);
    HopVibeCtrl(&UCar2);
    carStatusEffect();

    tGameCtrl.time--;
    if (tGameCtrl.time == 0) {
        tGameCtrl.mode_up = 1;
    }
    tDispInfo.time = (tGameCtrl.time + 59) / 60;
    if (tGameCtrl.mode_up) {
        if (is_advertize()) {
            tSubWork.timer[0] = 0;
            Efx_gameUp();
            cmn_fadeOut_submode(tOrder.sub_mode + 3, tTitleSaveGame.game_after_return);
            return;
        }
        if (tGameCtrl.time == 0) {
            MC_req(0x83F05);
        }
        tSubWork.timer[0] = 0;
        tOrder.sub_mode++;
        EfxStage_ReqAnim(&tEfx, 5, 0, 30);
        Pad_setAct(0, 0, 0, 0);
        Pad_setAct(1, 0, 0, 0);
    }

    return;
}

/*
================
hopctlr_adv_end

Keeps both cars hopping, tracking height records and playing effects while fading out at the end of attract mode
================
*/
void hopctlr_adv_end(void)
{
    int hi;

    PF_HopDisp(&tDispInfo, 0);

    Cars_hopping();
    GameCarCtrl_CalcDamage(0, &UCar1);
    GameCarCtrl_CalcDamage(1, &UCar2);
    GameCarCtrl_CalcBattery(0);
    GameCarCtrl_CalcBattery(1);
    tDispInfo.battery1 = GameCarCtrl_GetCurrentBattery(0);
    tDispInfo.battery2 = GameCarCtrl_GetCurrentBattery(1);
    tDispInfo.damage1 = GameCarCtrl_GetCurrentDamage(0);
    tDispInfo.damage2 = GameCarCtrl_GetCurrentDamage(1);

    hop_effect_ctrl();
    hop_camera_ctrl();

    if (tGameCtrl.hop_disp_timer1 > 0) {
        tGameCtrl.hop_disp_timer1--;
    }
    tGameCtrl.point_add_p1 = 0;
    hi = GetTireHi(0);
    if (hi < 0) {
        hi = 0;
    }
    if (hi == tDispInfo.hop1_now) {
        tGameCtrl.hop_fever1 += hi >> 3;
    }
    tDispInfo.hop1_now = hi;
    if (hi > tGameCtrl.hop_hi_p1) {
        tGameCtrl.point_add_p1 = hi - tGameCtrl.hop_hi_p1;
        tGameCtrl.hop_hi_p1 = hi;
        tDispInfo.hop1 = hi;
        tGameCtrl.hop_disp_timer1 = 30;
    }

    if (tGameCtrl.hop_disp_timer2 > 0) {
        tGameCtrl.hop_disp_timer2--;
    }
    tGameCtrl.point_add_p2 = 0;
    hi = GetTireHi(1);
    if (hi < 0) {
        hi = 0;
    }
    if (hi == tDispInfo.hop2_now) {
        tGameCtrl.hop_fever2 += hi >> 3;
    }
    tDispInfo.hop2_now = hi;
    if (hi > tGameCtrl.hop_hi_p2) {
        tGameCtrl.point_add_p2 = hi - tGameCtrl.hop_hi_p2;
        tGameCtrl.hop_hi_p2 = hi;
        tDispInfo.hop2 = hi;
        tGameCtrl.hop_disp_timer2 = 30;
    }

    TireSmokeCtrl(&UCar1);
    TireSmokeCtrl(&UCar2);
    carStatusEffect();

    cmn_fadeout_wait();
}

/*
================
PLightCtlr

Sweeps the scene's point light back and forth along Z in a cosine wave. The mode parameter is unused.
================
*/
void PLightCtlr(int mode)
{
    static float timer = 0.0f;

    timer += PI / 240.0f;
    if (timer > PI * 2.0f) {
        timer -= PI * 2.0f;
    }

    pDefaultGC->light.ptPoint_light->fvPosition[0] = 340.0f;
    pDefaultGC->light.ptPoint_light->fvPosition[2] = cosf(timer) * 700.0f;
    pDefaultGC->light.ptPoint_light->fvPosition[1] = -50.0f;
}

/*
================
hop_param_init

Finds the two players' starting markers in the stage scene, places both cars, and resets match scores, timer, HUD fields and camera bias
================
*/
static void hop_param_init(void)
{
    int ii;

    for (ii = 0; ii < tSG_BG.num_obj; ii++) {
        if (tSG_BG.tScnf.data[ii].game_flag & 1) {
            obj_p1 = ii;
        }
        if (tSG_BG.tScnf.data[ii].game_flag & 2) {
            obj_p2 = ii;
        }
    }

    SetPositionXZofCarobj(&UCar1, tSG_BG.obj[obj_p1].pos.x, tSG_BG.obj[obj_p1].pos.z);
    SetPositionXZofCarobj(&UCar2, tSG_BG.obj[obj_p2].pos.x, tSG_BG.obj[obj_p2].pos.z);

    tGameCtrl.hop_hi_p1 = tGameCtrl.hop_hi_p2 = 0;
    tGameCtrl.hop_fever1 = tGameCtrl.hop_fever2 = 0;
    tGameCtrl.point_add_p1 = tGameCtrl.point_add_p2 = 0;
    tGameCtrl.hop_point_p1 = tGameCtrl.hop_point_p2 = 0;

    tDispInfo.name1 = TableInterface_TeamName(0);
    tDispInfo.name2 = TableInterface_TeamName(1);
    tDispInfo.hop1_now = 0;
    tDispInfo.hop2_now = 0;
    tDispInfo.hop1 = 0;
    tDispInfo.hop2 = 0;

    tGameCtrl.time = tTitleSaveGame.play_time;
    if (tGameCtrl.time > 3600) {
        tGameCtrl.time = 3600;
    }
    if (is_advertize()) {
        tGameCtrl.time = 3600;
    }
    tDispInfo.time = (tGameCtrl.time + 59) / 60;

    tDispInfo.battery1 = GameCarCtrl_GetCurrentBattery(0);
    tDispInfo.battery_max1 = GameCarCtrl_GetMaxBattery(0);
    tDispInfo.battery2 = GameCarCtrl_GetCurrentBattery(1);
    tDispInfo.battery_max2 = GameCarCtrl_GetMaxBattery(1);
    tDispInfo.damage1 = GameCarCtrl_GetCurrentDamage(0);
    tDispInfo.damage2 = GameCarCtrl_GetCurrentDamage(1);
    tDispInfo.damage_max1 = GameCarCtrl_GetMaxDamage(0);
    tDispInfo.damage_max2 = GameCarCtrl_GetMaxDamage(1);
    TableInterface_SetResultStatus(0);

    tDispInfo.item1[0] = 0;
    tDispInfo.item1[1] = 0;
    tDispInfo.item2[0] = 1;
    tDispInfo.item2[1] = 1;

    tGameCtrl.mode_up = 0;
    tGameCtrl.adv_player = -1;
    tGameCtrl.cam_mode = 0;
    tGameCtrl.cam_p1_rate = 0.5f;
    tGameCtrl.cam_p1_rate_tmp = 0.5f;
}

/*
================
hopgame_draw

Steps both cars' physics while unpaused, then draws both cars, custom tyres, the stage background and the car shadows
================
*/
static void hopgame_draw(void)
{
    int mode2;

    if (!gPause) {
        mode2 = 0;
        if (!is_advertize()) {
            if (TableInterface_IsCPU(1)) {
                mode2 = 1;
            }
        }
        Cars_ex(&UCar1, 0);
        Cars_ex(&UCar2, mode2);
    }

    SG_draw(&tSG_Car, &pDefaultGC->view_clip, tConfig.DrawEventColi, 8);
    SG_draw(&tSG_Car2, &pDefaultGC->view_clip, tConfig.DrawEventColi, 8);
    CustomTire_disp(&tCtmTire_1P);
    SG_draw(&tSG_BG, &pDefaultGC->view_clip, tConfig.DrawEventColi, 1);

    SG_draw_shadow(&tSG_Car, &pDefaultGC->view_clip);
    SG_draw_shadow(&tSG_Car2, &pDefaultGC->view_clip);
}

int se_time[2] = { 0 };

/*
================
Hop_Ueda_PadCtrl

Drives a car's front hydraulic switches from the Triangle button and ticks its sound cooldown timer
================
*/
void Hop_Ueda_PadCtrl(StCAROBJ *pCar, int PadKey)
{
    if (PadKey & SCE_PADRup) {
        pCar->PAD.IsDigHYD_FL = 1;
        pCar->PAD.IsDigHYD_FR = 1;
        if (pCar->SUS[0].IsSECCHI | pCar->SUS[1].IsSECCHI) {
            if (se_time[pCar->ObjectNum] == 0) {
                se_time[pCar->ObjectNum] = 30;
            }
        }
    } else {
        pCar->PAD.IsDigHYD_FL = 0;
        pCar->PAD.IsDigHYD_FR = 0;
    }

    if (se_time[pCar->ObjectNum] > 0) {
        se_time[pCar->ObjectNum]--;
    }
}

/*
================
GameCmnInit

Clears the pause flag and applies the stage's default camera, ambient colour and lighting
================
*/
void GameCmnInit(void)
{
    gPause = 0;
    SG_setDefaultCamera(&tSG_BG);
    SetAmbient(&pDefaultGC->light, 0.1f, 0.1f, 0.1f, 1.0f);
    SG_setDefaultLight(&tSG_BG);
}

/*
================
BG_init

Presets the car and stage scenes, sets up the HUD, stage effects and crowd, and starts the stage music outside training and attract modes
================
*/
void BG_init(void)
{
    SG_calcPreset(&tSG_Car);
    SG_calcPreset(&tSG_Car2);
    SG_calcPreset(&tSG_BG);

    PF_reset(&tDispInfo);
    EfxStage_create(&tEfx, &tSG_BG, &tSG_AA);
    Dragon_init();
    Audence_ctrl_init();
    Audence_set(1, 0);

    if (!tTitleSaveGame.training_flag && !is_advertize()) {
        PlayGameStream(0x3F12);
    }
}

/*
================
HopGameInit

Initialises the hopping camera, hop effects, match parameters, CPU bot targets, car effects and car status alerts
================
*/
void HopGameInit(void)
{
    HopCameraInit();
    hop_effect_init();
    hop_param_init();

    Bot_Init();
    tGameCtrl.play_mode = 1;
    Bot_Target(&tGameCtrl.play_mode, &UCar1, &tGameCtrl.hop_hi_p1, &UCar2, &tGameCtrl.hop_hi_p2);

    Efx_Car_init(&tSG_Car, &tSG_Car2);
    carStatusEffect_init();
}

static int hop_cnt = 0;

/*
================
HopGameCtrl

Runs the hopping game mode from setup through the main frame loop until the main mode changes, then records final scores and releases resources
================
*/
void HopGameCtrl(void)
{
    int mode = tOrder.main_mode;

    SubModeWorkInit();
    OpenGameSePachage();

    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    GameCmnInit();
    BG_init();
    HopGameInit();

    adv_timer = 900;
    Framework_setup(&pDefaultGC->fw);
    Framework_setBGCOL(&pDefaultGC->fw, 0, 0, 0);
    ReqSmokeLauncher(128, 8);
    Cars_init();

    if (tTitleSaveGame.training_flag || is_advertize()) {
        EfxStage_ReqAnim(&tEfx, 1, 0, 30);
        Cars_shoteiichi();
    } else {
        EfxStage_ReqAnim(&tEfx, 0, 0, 30);
    }

    OpenGameSndManager();
    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        FP_frame_init();
        hopctlr_jump[tOrder.sub_mode]();
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 50000.0f);
        Audence_ctrl();
        hopgame_draw();
        TableInterface_DoLensFlare();
        MC_main();
        Event();
        ExGameSndManager();
        GC_frameEnd(pDefaultGC);
    }

    EfxStage_destroy(&tEfx);
    Bot_Delete();
    TableInterface_SetPoint(0, tGameCtrl.hop_hi_p1);
    TableInterface_SetPoint(1, tGameCtrl.hop_hi_p2);
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);

    if (is_advertize()) {
        loading_all_destory();
    }
    CloseAllSnd();
}

/*
================
move_pos

Eases pos toward toPos by 0.6 percent of their difference each call. The tmp parameter is unused.
================
*/
void move_pos(StVector4 *pos, StVector4 *toPos, StVector4 *tmp)
{
    StVector4 sub;

    sceVu0SubVector(&sub.x, &toPos->x, &pos->x);
    sceVu0ScaleVector(&sub.x, &sub.x, 0.006f);
    sceVu0AddVector(&pos->x, &pos->x, &sub.x);

    return;
}

/*
================
HopCameraInit

Zeroes the hopping camera movement speed and sets the default camera field of view
================
*/
void HopCameraInit(void)
{
    cam_mov_spd = *(StVector4 *) fvZero;
    pDefaultGC->camera.viewangle = 1.1f;
}

/*
================
HopCamera

Positions and aims the hopping camera and eases its field of view according to mode (0, 1 or 2) and the player-1 bias p1rate
================
*/
void HopCamera(int mode, float p1rate)
{
    StVector4 pos;
    float rate = fabsf(p1rate - 0.5f);
    float rr = p1rate * PI + PI / 2.0f;
    float va = 0.0f;
    static float elv = 0.0f;
    float hi;

    elv += 0.005f;
    if (elv > PI) {
        elv -= PI * 2.0f;
    }
    hi = fabsf(sinf(elv) * 300.0f);

    switch (mode) {
    case 0:
        if (rate < 0.15f) {
            rate *= 0.3f;
        }
        pos.y = -15.0f - rate * 600.0f;
        rr = (p1rate - 0.5f) * 2.5f + PI;
        pos.x = sinf(rr) * 950.0f;
        pos.z = cosf(rr) * 950.0f;
        move_pos(&pDefaultGC->camera.pos, &pos, &cam_mov_spd);
        cam_head2pos(0, 0, p1rate);
        va = rate * 0.25 + 0.76f;
        break;
    case 1:
        rr = p1rate * PI - PI / 2.0f;
        pos.y = -305.0f + rate * 200.0f - hi;
        pos.x = sinf(rr) * 950.0f;
        pos.z = cosf(rr) * 950.0f;
        move_pos(&pDefaultGC->camera.pos, &pos, &cam_mov_spd);
        cam_head2pos(0, 0, 0.5f);
        va = 0.83f - rate * 0.4;
        break;
    case 2:
        pos.y = sinf(rr * 4.0f) * 60.0f - 65.0f - hi;
        pos.x = sinf(rr) * 950.0f;
        pos.z = -950.0f;
        move_pos(&pDefaultGC->camera.pos, &pos, &cam_mov_spd);
        cam_head2pos(0, 0, p1rate);
        va = 0.95f - fabs(cosf(p1rate * PI)) * 0.43f;
        break;
    }

    pDefaultGC->camera.viewangle += (va - pDefaultGC->camera.viewangle) * 0.0075f;
}

/*
================
cam_head2pos

Aims the default camera slightly above the midpoint between both cars. All three parameters are unused.
================
*/
void cam_head2pos(int tire_p1, int tire_p2, float rate1p)
{
    StVector4 upv = { 0.0f, 1.0f, 0.0f, 1.0f };
    StVector4 target;

    sceVu0InterVector(&target.x, &tSG_Car.obj->pos.x, &tSG_Car2.obj->pos.x, 0.5f);
    target.y -= 60.0f;
    cameraToTarget(&pDefaultGC->camera, pDefaultGC->camera.pos, target, upv);

    return;
}

/*
================
carStatusEffect_init

Resets the broken-car and empty-battery announcer flags for both players
================
*/
void carStatusEffect_init(void)
{
    is_break[0] = is_break[1] = 0;
    is_empty[0] = is_empty[1] = 0;
}

/*
================
carStatusEffect

Emits damage smoke for broken cars and requests announcer lines when either car is broken or out of battery
================
*/
void carStatusEffect(void)
{
    if (GameCarCtrl_GetCurrentDamage(0) == GameCarCtrl_GetMaxDamage(0)) {
        BreakCarSmoke(&UCar1);
        // BUG: the first frame asks for no voice and every later one does; the test is the wrong way round, here and in the three below
        if (is_break[0]) {
            MC_req(0x73F00);
        }
        is_break[0] = 1;
    }

    if (GameCarCtrl_GetCurrentDamage(1) == GameCarCtrl_GetMaxDamage(1)) {
        BreakCarSmoke(&UCar2);
        if (is_break[1]) {
            MC_req(0x73F00);
        }
        is_break[1] = 1;
    }

    if (tDispInfo.battery1 <= 0) {
        if (is_empty[0]) {
            MC_req(0x73F03);
        }
        is_empty[0] = 1;
    }

    if (tDispInfo.battery2 <= 0) {
        if (is_empty[1]) {
            MC_req(0x73F03);
        }
        is_empty[1] = 1;
    }
}

/*
================
is_advertize

Returns non-zero when both players are CPU-controlled (attract mode), and 0 otherwise
================
*/
int is_advertize(void)
{
    return TableInterface_IsCPU(1) & TableInterface_IsCPU(0);
}
