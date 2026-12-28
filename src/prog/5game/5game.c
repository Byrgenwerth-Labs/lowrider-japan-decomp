// 5game.c -- the dancing game: the entrance, the rounds with their dance steps, the points for the transform steps, the end, and what the players see

// The original's file had no prototype for Vibe_ctrl()
#define Vibe_ctrl SharedVibe_ctrl
#include "common.h"
#undef Vibe_ctrl
#undef Vibe_ctrl

static void CallTransformSound(int playerID);
static void CallTransformActuator(int playerID);
static StLevelData *SelectGameTable(void);
static void DanceCarPosSetting(int playerID, float xx, float zz, float rot);
static int set_round_5game(void);
static void gamectrl_roung_5game_ResetCar(void);
static void hydro_sound(int playerID);
static void game_ctrl_play_5game_carinput(int playerID);
static void game_ctrl_play_5game_transforminput(int playerID);
static void game_ctrl_play_5game_careffect_init(void);
static void game_ctrl_play_5game_careffect_brokenBonus(int playerID);
static void game_ctrl_play_5game_careffect(int playerID);
static void dance_damage_effect(void);
static void dance_keycontroll(int playerID);
static void dance_stage_DanceMenu_FinishEffect(void);
static void gamectrl_play_5game_playrule(void);
static void game_init_data(void);
static void set_gameresult(void);
static void set_game_carset(void);
static void Flash_Draw(void);
static void DanceConsole_Display(void);
static void game_draw(void);
static void game_DispInfo_Init(StLevelData *pLevel);
static void Sound_Init(void);
enum _gamectrl_jump_enum {
    GAME_CTRL_FADEIN = 0,
    GAME_CTRL_INTRO = 1,
    GAME_CTRL_START = 2,
    GAME_CTRL_ROUND = 3,
    GAME_CTRL_PLAY = 4,
    GAME_CTRL_TRANSFORMRESULT = 5,
    GAME_CTRL_END = 6,
    GAME_CTRL_FADEOUT = 7
};

static void gamectrl_intro_5game(void);
static void gamectrl_start_5game(void);
static void gamectrl_round_5game(void);
static void gamectrl_play_5game(void);
static int transformresult_startstep(void);
static int transformresult_up_to_total(void);
static int transformresult_spin_to_total(void);
static int transformresult_special_to_total(void);
static int transformresult_total_to_point(void);
static int transformresult_endstep(void);
static void gamectrl_transformresult_5game(void);
static void gamectrl_end_5game(void);

static u_long voice_kansei_tbl[] = { 0x33F02, 0x33F01, 0x33F03, 0x33F02 };
static int ViewDanceDisplay = 0;
static void (*gamectrl_jump[])() = {
    cmn_fadein_wait, gamectrl_intro_5game, gamectrl_start_5game, gamectrl_round_5game, gamectrl_play_5game,
    gamectrl_transformresult_5game, gamectrl_end_5game, cmn_fadeout_wait
};
StDanceGameCtrl tDanceCtrl;
static int obj_p1;
static int obj_p2;
static StEvPadHelp *pEvHelp;
static int damageOld[2];
static int p1_spin[2];
static int p2_spin[2];
static int is_break[2];
static int is_empty[2];

/*
================
CallTransformSound

Plays the sounds of a car whose front or rear begins to be lifted or let down
================
*/
static void CallTransformSound(int playerID)
{
    if (IsTransformActivate(playerID, 0) == 1) {
        RequestSndCarSe(0x13F00);
        if (RndGen() & 8) {
            RequestSndCarSe(0x13F02);
        }
    } else {
        if (IsTransformActivate(playerID, 0) == -1) {
            RequestSndCarSe(0x13F02);
        }
    }
    if (IsTransformActivate(playerID, 1) == 1) {
        RequestSndCarSe(0x13F00);
        if (RndGen() & 8) {
            RequestSndCarSe(0x13F02);
        }
    } else {
        if (IsTransformActivate(playerID, 1) == -1) {
            RequestSndCarSe(0x13F02);
        }
    }
}

static float Actuator[2] = { 0.0f };

/*
================
CallTransformActuator

Shakes a player's pad while the front or the rear of his car moves, if the options allow it
================
*/
static void CallTransformActuator(int playerID)
{
    if (!TableInterface_IsCPU(playerID)) {
        if (IsTransformActivate(playerID, 0)) {
            Actuator[playerID] = 8.0f;
        }
        if (IsTransformActivate(playerID, 1)) {
            Actuator[playerID] = 8.0f;
        }
        if (tTitleSaveGame.config.useVibe) {
            if (!TableInterface_IsCPU(playerID)) {
                Vibe_ctrl(playerID, Actuator[playerID]);    // BUG: without a prototype, so a `double` where the function takes a `float`
            }
        }
        Actuator[playerID] = 0.0f;
    }
}

/*
================
SelectGameTable

Returns the table of the stage that is being played
================
*/
static StLevelData *SelectGameTable(void)
{
    StLevelData *pLevel;
    StMODEIF *ptableMode;

    ptableMode = TableInterface_Mode();
    if (TableInterface_IsGameMode() == GT_GAMEMODE_SCENARIO) {
        pLevel = GetGameTable(TableInterface_IsGameMode(), ptableMode->gamePlay, ptableMode->scenario.area, ptableMode->scenario.stage);
    } else {
        pLevel = GetGameTable(TableInterface_IsGameMode(), ptableMode->gamePlay, ptableMode->arcade.mode, ptableMode->arcade.playCount);
    }
    return pLevel;
}

/*
================
DanceCarPosSetting

Puts a car on its place for the dance and gives it back to its driver
================
*/
static void DanceCarPosSetting(int playerID, float xx, float zz, float rot)
{
    SetCircleWallHit(GetCarObject(playerID), GetWallHitObj());
    BedDance_SetBodyPosition(playerID, xx, zz, rot);
    ResetPowerOfCarobj(GetCarObject(playerID));
    ExitAutopilotCarobj(GetCarObject(playerID));
    SetFixposHoseiOfCarobj(GetCarObject(playerID));
    EnableSeOfCarobj(GetCarObject(playerID));
}

/*
================
set_round_5game

Finds the round that belongs to the present time and its dance step. Returns 1 when the step has changed.
================
*/
static int set_round_5game(void)
{
    StLevelData *pLevel;
    int ret;
    int ii;

    pLevel = SelectGameTable();
    ret = 0;
    for (ii = 0; ii < tDanceCtrl.round_max + 1; ii++) {
        if (tDanceCtrl.time < pLevel->round[ii].time) {
            if (pLevel->round[ii].play_dance != tDanceCtrl.play_mode) {
                ret = 1;
            }
            tDanceCtrl.play_mode = pLevel->round[ii].play_dance;
            tDanceCtrl.round = ii;
            break;
        }
    }
    return ret;
}

/*
================
gamectrl_roung_5game_ResetCar

Puts the cars back in their places for the next round, each as its dance step begins. A car whose damage is complete keeps lying as it is.
================
*/
static void gamectrl_roung_5game_ResetCar(void)
{
    StRoundDisplay *pRndDisplay;

    pRndDisplay = &roundDisplayList[tDanceCtrl.play_mode];
    ResetOutenOfCarobj(GetCarObject(0));
    SetCarTransFormResetRotation(0, 0);
    SetCarTransFormResetRotation(1, 1);    // BUG: the second player's rear, as below; the first player's was meant
    BedDance_SetBodyPosition(0, -250.0f, 100.0f, 165.0f);
    if (GameCarCtrl_GetCurrentDamage(0) != GameCarCtrl_GetMaxDamage(0)) {
        StandingPosition(pRndDisplay->standingMode, GetCarObject(0));
    }
    if (BedDance_RegistPlayerNum() >= 2) {
        ResetOutenOfCarobj(GetCarObject(1));
        SetCarTransFormResetRotation(1, 0);
        SetCarTransFormResetRotation(1, 1);
        BedDance_SetBodyPosition(1, 250.0f, 100.0f, -165.0f);
        if (GameCarCtrl_GetCurrentDamage(1) != GameCarCtrl_GetMaxDamage(1)) {
            StandingPosition(pRndDisplay->standingMode, GetCarObject(1));
        }
    }
}

static int roundAnimtable[] = { 2, 3, 4 };

/*
================
gamectrl_round_5game

The three seconds in front of a round: announces the dance step, shows its buttons, and sets the camera's path.
================
*/
static void gamectrl_round_5game(void)
{
    StRoundDisplay *pRndDisplay;

    pRndDisplay = &roundDisplayList[tDanceCtrl.play_mode];
    if (tSubWork.val[2] == 0) {
        EfxStage_ReqAnim(&tEfx, roundAnimtable[pRndDisplay->changeRound], 0, 30);
        if (RndGen() & 2) {
            RequestSndKansei(voice_kansei_tbl[RndGen() % 3]);
        }
        PlaySndVOICE(0x23F00);
        gamectrl_roung_5game_ResetCar();
    }
    BedDance_GameState_ExCarRoutine(0);
    if (BedDance_RegistPlayerNum() >= 2) {
        BedDance_GameState_ExCarRoutine(1);
    }
    if (tSubWork.val[2] == 0) {
        MC_randamBad();
    }
    if (tSubWork.val[2] == 60) {
        GameMCSound_DanceMenu(tDanceCtrl.play_mode);
    }
    if (tSubWork.val[2] == 120) {
        MC_randamGood();
    }
    tSubWork.val[2]++;
    if (tSubWork.val[2] == 30) {
        pEvHelp->pad_mode = pRndDisplay->pattern;
        pEvHelp->num_btn = pRndDisplay->itemNum;
        pEvHelp->btn_tbl = pRndDisplay->item;
        pEvHelp->str = pRndDisplay->string;
        pEvHelp->mode = 0;
    }
    if (tSubWork.val[2] == 120) {
        if (RndGen() & 2) {
            RequestSndKansei(voice_kansei_tbl[RndGen() % 3]);
        }
    }
    if (tSubWork.val[2] > 180) {
        tSubWork.val[2] = 0;
        if (tDanceCtrl.play_mode >= PERF_DANCEEVENT_TRANSFORM && tDanceCtrl.play_mode <= PERF_DANCEEVENT_BEDDANCE) {
            pEvHelp->stay_mode = 1;
        }
        BedDance_SetCameraPath(pRndDisplay->camPathNo);
        DanceCamera_SelectSet(pRndDisplay->camPathNo);
        BedDance_SetActiveCamera(1);
        BedDance_StartInit();
        EnableOmoriOfCarobj(GetCarObject(0));
        EnableOmoriOfCarobj(GetCarObject(1));
        Bot_ThinkStop(0);
        tOrder.sub_mode++;
    }
}

static int sound_time[2] = { 0 };

/*
================
hydro_sound

Counts how long a car's hydraulics are heard: 40 pictures from the last press of a button with a wheel on the ground. Nothing else reads the count.
================
*/
static void hydro_sound(int playerID)
{
    int touch;
    int cnt = 0;
    int IsSound;
    int targetTrg;

    IsSound = 0;
    targetTrg = trg1;
    touch = IsTouchWheelToGround(playerID, GetCarObject(playerID));
    IsChangeWheelHeight(playerID, touch, GetCarObject(playerID));
    if (playerID == 1) {
        targetTrg = trg2;
    }
    for (cnt = 0; cnt < 4; cnt++) {
        if (touch >> cnt & 1) {
            if (targetTrg & 0x0F) {
                IsSound = 1;
            } else if (targetTrg & 0xF0) {
                IsSound = 1;
            }
        }
    }
    if (IsSound) {
        sound_time[playerID] = 40;
    }
    if (sound_time[playerID] > 0) {
        sound_time[playerID]--;
    }
}

/*
================
game_ctrl_play_5game_Effect_Play

Moves the camera while a special trick is shown
================
*/
void game_ctrl_play_5game_Effect_Play(void)
{
    int trig;
    int target;

    trig = 0;
    if (tDanceCtrl.effectTrigger & 0x0200) {           // the left stick
        trig = 0;
    } else if (tDanceCtrl.effectTrigger & 0x0400) {    // the right stick
        trig = 1;
    }
    if (tDanceCtrl.effectMargin < 0) {
        target = tDanceCtrl.effectFeats.playCameraNo;
    } else {
        target = tDanceCtrl.effectFeats.marginCameraNo;
    }
    play_cameraEffect(tDanceCtrl.effectPlayer, trig, target);
}

/*
================
game_ctrl_play_5game_carinput

Takes the buttons of a player for a hop or a seesaw, unless his car is broken, and counts down how long his points are shown
================
*/
static void game_ctrl_play_5game_carinput(int playerID)
{
    int *pDancePoint;
    int *pDispTimer;

    pDancePoint = &tDanceCtrl.dance_point1;
    pDispTimer = &tDanceCtrl.bed_disp_timer2;
    if (playerID == 1) {
        pDancePoint = &tDanceCtrl.dance_point2;
    }
    if (GameCarCtrl_GetCurrentDamage(playerID) < GameCarCtrl_GetMaxDamage(playerID)) {
        BedDance_ExInput(playerID);
        BedDance_SetPoint(playerID, *pDancePoint);
    }
    if (*pDispTimer > 0) {
        --*pDispTimer;
    }
}

/*
================
game_ctrl_play_5game_transforminput

Takes the buttons of a player for a transform step, unless his car is broken, and works out his points for turning and lifting so far
================
*/
static void game_ctrl_play_5game_transforminput(int playerID)
{
    StCarAward *pAward;
    int *pDancePoint;

    pDancePoint = &tDanceCtrl.dance_point1;
    if (playerID == 1) {
        pDancePoint = &tDanceCtrl.dance_point2;
    }
    *pDancePoint = BedDance_GetPoint(playerID);
    pAward = BedDance_GetCarAward(playerID);
    BedDance_Transform_SetSpinPoint(playerID, (pAward->spinCount[1] + pAward->spinCount[0]) / 4);
    BedDance_Transform_SetElevetionPoint(playerID, (pAward->upCount[1] + pAward->upCount[0]) / 6);
    if (GameCarCtrl_GetCurrentDamage(playerID) < GameCarCtrl_GetMaxDamage(playerID)) {
        BedDance_Input(playerID);
    }
}

/*
================
game_ctrl_play_5game_careffect_init

Forgets which cars are broken and whose batteries are empty
================
*/
static void game_ctrl_play_5game_careffect_init(void)
{
    is_break[0] = is_break[1] = is_empty[0] = is_empty[1] = 0;
}

/*
================
game_ctrl_play_5game_careffect_brokenBonus

Gives a player 300 points when his car breaks
================
*/
static void game_ctrl_play_5game_careffect_brokenBonus(int playerID)
{
    int point;    // our name

    point = BedDance_GetPoint(playerID);
    BedDance_SetPoint(playerID, point + 300);
    ReqBodyMoney(playerID, 1, 300);
}

/*
================
game_ctrl_play_5game_careffect

Smoke, shaking and voices for the state of a car. When it breaks and when its battery is empty the speaker says so, once.
================
*/
static void game_ctrl_play_5game_careffect(int playerID)
{
    TireSmokeCtrl(GetCarObject(playerID));
    HopVibeCtrl(GetCarObject(playerID));
    hydro_sound(playerID);
    if (GameCarCtrl_GetCurrentDamage(playerID) == GameCarCtrl_GetMaxDamage(playerID)) {
        BreakCarSmoke(GetCarObject(playerID));
        if (!is_break[playerID]) {
            MC_req(0x73F00);
            game_ctrl_play_5game_careffect_brokenBonus(playerID);
            is_break[playerID] = 1;
        }
    }
    if (GameCarCtrl_GetCurrentBattery(playerID) <= 0) {
        if (!is_empty[playerID]) {
            MC_req(0x73F03);
            is_empty[playerID] = 1;
        }
    }
}

/*
================
dance_damage_effect

Lets sparks fly at the ends of a car whose damage has just grown, from the wheels that are off the ground
================
*/
static void dance_damage_effect(void)
{
    StVector4 pos;

    if (tDispInfo.damage1 != damageOld[0]) {
        if (!IsSecchiOfCarobj(GetCarObject(0), FRONT_LEFT)) {
            pos = Efx_getCarObjWorldPos(0, OT_Lowerarm_L);
            ReqSparkLauncher(pos.x, pos.y, pos.z, -PI * 0.35f, pDefaultGC->fw.counter * 0.02f);
        }
        if (!IsSecchiOfCarobj(GetCarObject(0), FRONT_RIGHT)) {
            pos = Efx_getCarObjWorldPos(0, OT_Lowerarm_R);
            ReqSparkLauncher(pos.x, pos.y, pos.z, -PI * 0.32f, pDefaultGC->fw.counter * -0.04f);
        }
        if (!IsSecchiOfCarobj(GetCarObject(0), REAR_LEFT)) {
            pos = Efx_getCarObjWorldPos(0, OT_bane_rl);
            ReqSparkLauncher(pos.x, pos.y, pos.z, -PI * 0.35f, pDefaultGC->fw.counter * 0.02f);
        }
        if (!IsSecchiOfCarobj(GetCarObject(0), REAR_RIGHT)) {
            pos = Efx_getCarObjWorldPos(0, OT_bane_rr);
            ReqSparkLauncher(pos.x, pos.y, pos.z, -PI * 0.32f, pDefaultGC->fw.counter * -0.04f);
        }
        damageOld[0] = tDispInfo.damage1;
    }
    if (tDispInfo.damage2 != damageOld[1]) {
        if (!IsSecchiOfCarobj(GetCarObject(1), FRONT_LEFT)) {
            pos = Efx_getCarObjWorldPos(1, OT_Lowerarm_L);
            ReqSparkLauncher(pos.x, pos.y, pos.z, -PI * 0.35f, pDefaultGC->fw.counter * 0.02f);
        }
        if (!IsSecchiOfCarobj(GetCarObject(1), FRONT_RIGHT)) {
            pos = Efx_getCarObjWorldPos(1, OT_Lowerarm_R);
            ReqSparkLauncher(pos.x, pos.y, pos.z, -PI * 0.32f, pDefaultGC->fw.counter * -0.04f);
        }
        if (!IsSecchiOfCarobj(GetCarObject(1), REAR_RIGHT)) {
            pos = Efx_getCarObjWorldPos(1, OT_bane_rl);    // BUG: the other rear wheel than the one asked for, here and in the next question
            ReqSparkLauncher(pos.x, pos.y, pos.z, -PI * 0.35f, pDefaultGC->fw.counter * 0.02f);
        }
        if (!IsSecchiOfCarobj(GetCarObject(1), REAR_LEFT)) {
            pos = Efx_getCarObjWorldPos(1, OT_bane_rr);
            ReqSparkLauncher(pos.x, pos.y, pos.z, -PI * 0.35f, pDefaultGC->fw.counter * 0.02f);
        }
        damageOld[1] = tDispInfo.damage2;
    }
}

/*
================
dance_keycontroll

A player's picture of a transform step: his buttons, his car's state and, unless it is broken, his special tricks.
================
*/
static void dance_keycontroll(int playerID)
{
    game_ctrl_play_5game_transforminput(playerID);
    game_ctrl_play_5game_careffect(playerID);
    if (is_break[playerID] != 1) {
        BedDance_InputEffect(playerID);
    }
}

/*
================
dance_stage_DanceMenu_FinishEffect

Lets the stage's effects off as soon as one of the players has done the finish
================
*/
static void dance_stage_DanceMenu_FinishEffect(void)
{
    int isFinishEffect;
    int cnt;

    isFinishEffect = 0;
    for (cnt = 0; cnt < 2; cnt++) {
        if (tDanceCtrl.finish[cnt]) {
            isFinishEffect = 1;
        }
    }
    if (isFinishEffect == 1) {
        EfxStage_LauchStageEffect(&tEfx);
    }
}

/*
================
gamectrl_play_5game_playrule

One picture of a dance step: batteries, damage and bonus time, then the players' buttons, which mean something else in the transform steps.
================
*/
static void gamectrl_play_5game_playrule(void)
{
    GameCarCtrl_CalcBattery(0);
    GameCarCtrl_CalcBattery(1);
    GameCarCtrl_CalcDamage(0, GetCarObject(0));
    GameCarCtrl_CalcDamage(1, GetCarObject(1));
    if (BedDance_IsBonus(0)) {
        BedDance_BonusTimeCount(0);
    }
    if (BedDance_IsBonus(1)) {
        BedDance_BonusTimeCount(1);
    }
    switch (tDanceCtrl.play_mode) {
    case PERF_DANCEEVENT_FRONTFINISH:
    case PERF_DANCEEVENT_REARFINISH:
    case PERF_DANCEEVENT_SIDEFINISH:
        dance_stage_DanceMenu_FinishEffect();
    default:
        game_ctrl_play_5game_carinput(0);
        game_ctrl_play_5game_careffect(0);
        if (BedDance_RegistPlayerNum() >= 2) {
            game_ctrl_play_5game_carinput(1);
            game_ctrl_play_5game_careffect(1);
        }
        ExVsCarsHit(GetCarHitList());
        dance_damage_effect();
        CheckCarAction(0, &tSG_Car, GetCarObject(0));
        if (BedDance_RegistPlayerNum() >= 2) {
            CheckCarAction(1, &tSG_Car2, GetCarObject(1));
        }
        break;
    case PERF_DANCEEVENT_TRANSFORM:
    case PERF_DANCEEVENT_FRONTDANCE:
    case PERF_DANCEEVENT_BEDDANCE:
        dance_keycontroll(0);
        if (BedDance_RegistPlayerNum() >= 2) {
            dance_keycontroll(1);
        }
        EfxStage_LauchStageEffect(&tEfx);
        BedDance_Transform_PointDisplay(128, 1);
        break;
    }
}

/*
================
gamectrl_play_5game

One picture of a round. While a special trick is shown nothing else happens. The pause can end the game.
When the time of the round is over the next one is announced, or first the points of a transform step are added up; after the last round comes the
end.
================
*/
static void gamectrl_play_5game(void)
{
    StLevelData *pLevel;
    int time;    // our name

    pLevel = SelectGameTable();
    if (tDanceCtrl.effectStop) {
        game_ctrl_play_5game_Effect_Play();
        BedDance_InputEffectCount();
        Pad_setAct(0, 0, 0, 0);
        Pad_setAct(1, 0, 0, 0);
        return;
    }
    if (pause_ctrl()) {
        tOrder.sub_mode += 2;
        tSubWork.timer[0] = 0;
        tDanceCtrl.round = tDanceCtrl.round_max;
        pEvHelp->mode = 3;
        pEvHelp->stay_mode = 1;
        MC_req(0x73F04);
        EfxStage_ReqAnim(&tEfx, 5, 0, 30);
    }
    if (gPause != 1) {
        time = (pLevel->round[tDanceCtrl.round].time - tDanceCtrl.time) / 60;    // nothing reads it
        Bot_Think();
        if (TableInterface_IsCPU(0) == 1) {
            pad1 = Bot_GetPad(0);
            trg1 = Bot_GetPad(1);    // BUG: the second player's; the first player's was meant
        }
        if (TableInterface_IsCPU(1) == 1) {
            pad2 = Bot_GetPad(1);
            trg2 = Bot_GetPad(1);
        }
        gamectrl_play_5game_playrule();
        BedDance_GameState_ExCarRoutine(0);
        if (BedDance_RegistPlayerNum() >= 2) {
            BedDance_GameState_ExCarRoutine(1);
        }
        tDanceCtrl.time++;
        if (set_round_5game()) {
            if (tDanceCtrl.round >= tDanceCtrl.round_max) {
                tOrder.sub_mode++;
                tSubWork.timer[0] = 0;
            } else {
                switch (pLevel->round[tDanceCtrl.round - 1].play_dance) {
                default:
                    tOrder.sub_mode--;
                    break;
                case PERF_DANCEEVENT_TRANSFORM:
                case PERF_DANCEEVENT_FRONTDANCE:
                case PERF_DANCEEVENT_BEDDANCE:
                    tOrder.sub_mode++;
                    tSubWork.timer[0] = 0;
                    tDanceCtrl.transformResultTimer = 120;
                    tDanceCtrl.transformResultTotalTimer = 0;
                    EfxStage_ReqAnim(&tEfx, 4, 0, 300);
                    SetCarTransFormResetRotation(0, 0);
                    SetCarTransFormResetRotation(0, 1);
                    SetCarTransFormResetRotation(1, 0);
                    SetCarTransFormResetRotation(1, 1);
                    DisableOmoriOfCarobj(GetCarObject(0));
                    DisableOmoriOfCarobj(GetCarObject(1));
                    break;
                }
            }
            sound_time[0] = sound_time[1] = 0;
            tDispInfo.time = -1;
            BedDance_SetActiveCamera(0);
            DanceCamera_RelseaseSet();
            Bot_ThinkStop(1);
            Pad_setAct(0, 0, 0, 0);
            Pad_setAct(1, 0, 0, 0);
        } else {
            tDispInfo.time = (pLevel->round[tDanceCtrl.round].time - tDanceCtrl.time) / 60 + 1;
        }
    }
}

/*
================
transformresult_startstep

The first step of adding up: shows the three numbers and sets the total to 0. Returns 1.
================
*/
static int transformresult_startstep(void)
{
    int p1spec;
    int p2spec;

    tDanceCtrl.transformResultTimer--;
    if (tDanceCtrl.transformResultTimer <= 0) {
        tDanceCtrl.transformResultTimer = 60;
        tDanceCtrl.transformResultStep++;
    }
    p1spec = BedDance_Transform_GetBonusPoint(0);
    p2spec = BedDance_Transform_GetBonusPoint(1);
    if (p1spec <= 0) {
        BedDance_Transform_SetBonusPoint(0, -1);
    }
    if (p2spec <= 0) {
        BedDance_Transform_SetBonusPoint(1, -1);
    }
    BedDance_Transform_SetTotalPoint(0, 0);
    BedDance_Transform_SetTotalPoint(1, 0);
    return 1;
}

/*
================
transformresult_up_to_total

Counts the points for lifting into the total, four in a second: 20 for each. Returns 1.
================
*/
static int transformresult_up_to_total(void)
{
    int p1up;
    int p2up;
    int isSound;

    isSound = 0;
    p1up = BedDance_Transform_GetElevetionPoint(0);
    p2up = BedDance_Transform_GetElevetionPoint(1);
    if (p1up <= 0 && p2up <= 0) {
        tDanceCtrl.transformResultTimer--;
        if (tDanceCtrl.transformResultTimer <= 0) {
            tDanceCtrl.transformResultTimer = 60;
            tDanceCtrl.transformResultStep++;
            MC_randamGood();
        }
        return 1;
    }
    if ((pDefaultGC->fw.counter & 0x0F) != 15) {
        return 1;
    }
    if (p1up > 0) {
        BedDance_Transform_SetElevetionPoint(0, p1up - 1);
        BedDance_Transform_SetTotalPoint(0, BedDance_Transform_GetTotalPoint(0) + 20);
        isSound = 1;
    }
    if (p2up > 0) {
        BedDance_Transform_SetElevetionPoint(1, p2up - 1);
        BedDance_Transform_SetTotalPoint(1, BedDance_Transform_GetTotalPoint(1) + 20);
        isSound = 1;
    }
    if (isSound) {
        PlaySndVOICE(0x3F00);
    }
    return 1;
}

/*
================
transformresult_spin_to_total

The same for the points for turning: 10 for each, and one more for every six times that the car was lifted. Returns 1.
================
*/
static int transformresult_spin_to_total(void)
{
    int p1spin;
    int p2spin;
    int isSound;
    StCarAward *pAward;
    int upOffset;

    isSound = 0;
    p1spin = BedDance_Transform_GetSpinPoint(0);
    p2spin = BedDance_Transform_GetSpinPoint(1);
    if (p1spin <= 0 && p2spin <= 0) {
        tDanceCtrl.transformResultTimer--;
        if (tDanceCtrl.transformResultTimer <= 0) {
            tDanceCtrl.transformResultTimer = 60;
            tDanceCtrl.transformResultStep++;
            MC_randamGood();
        }
        return 1;
    }
    if ((pDefaultGC->fw.counter & 0x0F) != 15) {
        return 1;
    }
    if (p1spin > 0) {
        BedDance_Transform_SetSpinPoint(0, p1spin - 1);
        pAward = BedDance_GetCarAward(0);
        upOffset = (pAward->upCount[1] + pAward->upCount[0]) / 6;
        BedDance_Transform_SetTotalPoint(0, BedDance_Transform_GetTotalPoint(0) + upOffset + 10);
        isSound = 1;
    }
    if (p2spin > 0) {
        BedDance_Transform_SetSpinPoint(1, p2spin - 1);
        pAward = BedDance_GetCarAward(1);
        upOffset = (pAward->upCount[1] + pAward->upCount[0]) / 6;
        BedDance_Transform_SetTotalPoint(1, BedDance_Transform_GetTotalPoint(1) + upOffset + 10);
        isSound = 1;
    }
    if (isSound) {
        PlaySndVOICE(0x3F00);
    }
    return 1;
}

/*
================
transformresult_special_to_total

The same for the points of the special tricks: 50 for each, and three more for each point that the car has for lifting or for turning, whichever are
fewer. Returns 1.
================
*/
static int transformresult_special_to_total(void)
{
    int p1special;
    int p2special;
    int isSound;
    StCarAward *pAward;
    int upOffset;
    int spinOffset;
    int tempOffset;

    isSound = 0;
    p1special = BedDance_Transform_GetBonusPoint(0);
    p2special = BedDance_Transform_GetBonusPoint(1);
    if (p1special <= 0 && p2special <= 0) {
        tDanceCtrl.transformResultTimer--;
        if (tDanceCtrl.transformResultTimer <= 0) {
            tDanceCtrl.transformResultTimer = 60;
            tDanceCtrl.transformResultStep++;
            MC_randamGood();
        }
        return 1;
    }
    if ((pDefaultGC->fw.counter & 0x0F) != 15) {
        return 1;
    }
    if (p1special > 0) {
        BedDance_Transform_SetBonusPoint(0, p1special - 1);
        pAward = BedDance_GetCarAward(0);
        upOffset = (pAward->upCount[1] + pAward->upCount[0]) / 6;
        spinOffset = (pAward->spinCount[1] + pAward->spinCount[0]) / 4;
        if (upOffset == spinOffset) {
            tempOffset = spinOffset;
        } else if (upOffset < spinOffset) {
            tempOffset = upOffset;
        } else {
            tempOffset = spinOffset;
        }
        BedDance_Transform_SetTotalPoint(0, BedDance_Transform_GetTotalPoint(0) + tempOffset * 3 + 50);
        isSound = 1;
    }
    if (p2special > 0) {
        BedDance_Transform_SetBonusPoint(1, p2special - 1);
        pAward = BedDance_GetCarAward(1);
        upOffset = (pAward->upCount[1] + pAward->upCount[0]) / 6;
        spinOffset = (pAward->spinCount[1] + pAward->spinCount[0]) / 4;
        if (upOffset == spinOffset) {
            tempOffset = upOffset;
        } else if (upOffset < spinOffset) {
            tempOffset = upOffset;
        } else {
            tempOffset = spinOffset;
        }
        BedDance_Transform_SetTotalPoint(1, BedDance_Transform_GetTotalPoint(1) + tempOffset * 3 + 50);
        isSound = 1;
    }
    if (isSound) {
        PlaySndVOICE(0x3F05);
    }
    return 1;
}

static int g_p1point = 0;
static int g_p2point = 0;

/*
================
transformresult_total_to_point

Counts the total into the players' points, one in each picture. Returns 1.
================
*/
static int transformresult_total_to_point(void)
{
    int p1Point;
    int p2Point;
    int isSound;

    p1Point = BedDance_Transform_GetTotalPoint(0);
    p2Point = BedDance_Transform_GetTotalPoint(1);
    if (p1Point <= 0 && p2Point <= 0) {
        tDanceCtrl.transformResultTimer--;
        if (tDanceCtrl.transformResultTimer <= 0) {
            tDanceCtrl.transformResultTimer = 60;
            tDanceCtrl.transformResultStep++;
            g_p1point += BedDance_GetPoint(0);
            g_p2point += BedDance_GetPoint(1);
            BedDance_SetPoint(0, g_p1point);
            BedDance_SetPoint(1, g_p2point);
            g_p2point = 0;
            g_p1point = 0;
            MC_randamGood();
        }
        return 1;
    }
    if (p1Point > 0) {
        g_p1point++;
        BedDance_Transform_SetTotalPoint(0, p1Point - 1);
        tDanceCtrl.dance_point1++;
        isSound = 1;
    }
    if (p2Point > 0) {
        g_p2point++;
        BedDance_Transform_SetTotalPoint(1, p2Point - 1);
        tDanceCtrl.dance_point2++;
        isSound = 1;
    }
    if ((pDefaultGC->fw.counter & 0x06) != 6) {
        return 1;
    }
    if (isSound) {
        PlaySndVOICE(0x3F04);
    }
    return 1;
}

/*
================
transformresult_endstep

The last step: adds what the cars have done to their sums for the whole game and starts from 0 again. Returns 0 when it is over.
================
*/
static int transformresult_endstep(void)
{
    StCarAward *pAward;
    int cnt;
    int ret;
    int special;
    int p1spec = 0;
    int p2spec = 0;

    ret = 1;
    special = 0;
    if (tDispInfo.item1[0] == 1) {
        special++;
    }
    if (tDispInfo.item1[1] == 1) {
        special++;
    }
    if (tDispInfo.item2[0] == 1) {
        special++;
    }
    if (tDispInfo.item2[1] == 1) {
        special++;
    }
    p1spec = p2spec = 0;
    if (special == 0) {
        p1spec = p2spec = -1;
    }
    BedDance_Transform_SetBonusPoint(0, p1spec);
    BedDance_Transform_SetBonusPoint(1, p2spec);
    BedDance_Transform_SetSpinPoint(0, 0);
    BedDance_Transform_SetSpinPoint(1, 0);
    BedDance_Transform_SetElevetionPoint(0, 0);
    BedDance_Transform_SetElevetionPoint(1, 0);
    for (cnt = 0; cnt < 2; cnt++) {
        pAward = BedDance_GetCarAward(cnt);
        pAward->totalUpCount += pAward->upCount[1];
        pAward->totalUpCount += pAward->upCount[0];
        pAward->totalSpinCount += pAward->spinCount[1];
        pAward->totalSpinCount += pAward->spinCount[0];
        pAward->upCount[0] = pAward->upCount[1] = 0;
        pAward->downCount[0] = pAward->downCount[1] = 0;
        pAward->spinCount[0] = pAward->spinCount[1] = 0;
    }
    tDanceCtrl.transformResultTimer--;
    if (tDanceCtrl.transformResultTimer <= 0) {
        tDanceCtrl.transformResultStep = 0;
        BedDance_Transform_SetTotalPoint(0, -1);
        BedDance_Transform_SetTotalPoint(1, -1);
        ret = 0;
    }
    return ret;
}

static int (*transform_result_substep[])() = {
    transformresult_startstep, transformresult_up_to_total, transformresult_spin_to_total,
    transformresult_special_to_total, transformresult_total_to_point, transformresult_endstep
};
static StEvEfxAnim *s_pAnim = NULL;

/*
================
gamectrl_transformresult_5game

Adds up the points of a transform step, one substep after the other, while the audience cheers. Goes on with the next round or, after the last one,
with the end.
================
*/
static void gamectrl_transformresult_5game(void)
{
    StLevelData *pLevel = SelectGameTable();    // our name

    switch (pLevel->round[tDanceCtrl.round - 1].play_dance) {
    default:
        if (tDanceCtrl.round >= tDanceCtrl.round_max) {
            tOrder.sub_mode++;
            tSubWork.timer[0] = 0;
            EfxStage_ReqAnim(&tEfx, 5, 0, 30);
        } else {
            tOrder.sub_mode -= 2;
        }
        break;
    case PERF_DANCEEVENT_TRANSFORM:
    case PERF_DANCEEVENT_FRONTDANCE:
    case PERF_DANCEEVENT_BEDDANCE:
        tDanceCtrl.transformResultTotalTimer++;
        if (tDanceCtrl.transformResultTotalTimer >= 300) {
            s_pAnim = EfxStage_ReqAnim(&tEfx, 4, 0, 300);
            tDanceCtrl.transformResultTotalTimer = 0;
        }
        if (s_pAnim) {
            if (!s_pAnim->is_play) {
                s_pAnim = NULL;
            }
        }
        if (!(*transform_result_substep[tDanceCtrl.transformResultStep])()) {
            tSubWork.timer[0] = 0;
            if (s_pAnim) {
                s_pAnim->force_end = 1;
            }
            if (tDanceCtrl.round_max <= tDanceCtrl.round) {
                tOrder.sub_mode++;
                EfxStage_ReqAnim(&tEfx, 5, 0, 30);
            } else {
                tOrder.sub_mode -= 2;
                tDanceCtrl.transformResultTotalTimer = 0;
            }
        }
        BedDance_Transform_PointDisplay(128, 1);
        EfxStage_LauchStageEffect(&tEfx);
        break;
    }
    BedDance_GameState_ExCarRoutine(0);
    if (BedDance_RegistPlayerNum() >= 2) {
        BedDance_GameState_ExCarRoutine(1);
    }
}

/*
================
gamectrl_end_5game

The end: shows "finish" for three seconds, unless a player has given up, and fades out.
================
*/
static void gamectrl_end_5game(void)
{
    pEvHelp->stay_mode = 1;
    BedDance_SetActiveCamera(0);
    Bot_ThinkStop(1);
    tDanceCtrl.play_mode = PERF_DANCEEVENT_NONE;
    if (TableInterface_GetResultStatus() == 0) {
        if (tSubWork.timer[0] == 0) {
            MC_req(0x83F05);
        }
        PF_Msg(0, -10, 1, 1.0f, 62);
        tSubWork.timer[0]++;
        if (tSubWork.timer[0] > 180) {
            tSubWork.timer[0] = 0;
            pEvHelp->mode = 2;
            pEvHelp = NULL;
            cmn_fadeOut_submode(tOrder.sub_mode + 1, tTitleSaveGame.game_after_return);
        }
    } else {
        if (tSubWork.timer[0] == 0) {
            Pad_setAct(0, 0, 0, 0);
            Pad_setAct(1, 0, 0, 0);
        }
        tSubWork.timer[0]++;
        if (tSubWork.timer[0] > 180) {
            tSubWork.timer[0] = 0;
            pEvHelp->mode = 2;
            pEvHelp = NULL;
            cmn_fadeOut_submode(tOrder.sub_mode + 1, tTitleSaveGame.game_after_return);
        }
    }
    ExVsCarsHit(GetCarHitList());
    DisableOmoriOfCarobj(GetCarObject(0));
    DisableOmoriOfCarobj(GetCarObject(1));
    BedDance_GameState_ExCarRoutine(0);
    if (BedDance_RegistPlayerNum() >= 2) {
        BedDance_GameState_ExCarRoutine(1);
    }
}

/*
================
game_init_data

Takes the camera, the light and the players' starting places from the stage's model, and starts to load the model of the special tricks
================
*/
static void game_init_data(void)
{
    int ii;

    SG_setDefaultCamera(&tSG_BG);
    pDefaultGC->vu1_setting.specular_rate = 1.1f;
    SG_setDefaultLight(&tSG_BG);
    TableInterface_CarID(0);
    TableInterface_CarID(1);
    tSubWork.val[0] = 1;
    for (ii = 0; ii < tSG_BG.num_obj; ii++) {
        if (tSG_BG.tScnf.data[ii].game_flag & 0x01) {
            obj_p1 = ii;
        }
        if (tSG_BG.tScnf.data[ii].game_flag & 0x02) {
            obj_p2 = ii;
        }
    }
    SetPositionXZofCarobj(GetCarObject(0), tSG_BG.obj[obj_p1].pos.x, tSG_BG.obj[obj_p1].pos.z);
    SetPositionXZofCarobj(GetCarObject(1), tSG_BG.obj[obj_p2].pos.x, tSG_BG.obj[obj_p2].pos.z);
    damageOld[0] = GameCarCtrl_GetCurrentDamage(0);
    damageOld[1] = GameCarCtrl_GetCurrentDamage(1);
    SG_read_init(&tSG_Waza, kFN_BG_WAZA_P64, 35, kFN_BG_WAZA_BIN);
}

static int tire_disp_p1 = 0;
static int tire_disp_p2 = 0;

/*
================
view_tireGround

Shows the height of each wheel that has just left the ground as money, once for each hop
================
*/
void view_tireGround(int playerID)
{
    int touch;
    int change;
    int *tireDisp;

    tireDisp = &tire_disp_p1;
    if (playerID == 1) {
        tireDisp = &tire_disp_p2;
    }
    tDispInfo.point_add_timer2 = tDispInfo.point_add_timer1 = 3;
    touch = IsTouchWheelToGround(playerID, GetCarObject(playerID));
    change = IsChangeWheelHeight(playerID, touch, GetCarObject(playerID));
    if (touch & 0x01) {
        *tireDisp &= ~0x01;
    } else if ((change & 0x01) && !(*tireDisp & 0x01)) {
        ReqMoney(playerID, 1, ChangeWheelHeight(playerID, FRONT_RIGHT) * 10.0f, 0);
        *tireDisp |= 0x01;
    }
    if (touch & 0x02) {
        *tireDisp &= ~0x02;
    } else if ((change & 0x02) && !(*tireDisp & 0x02)) {
        ReqMoney(playerID, 0, ChangeWheelHeight(playerID, FRONT_LEFT) * 10.0f, 0);
        *tireDisp |= 0x02;
    }
    if (touch & 0x04) {
        *tireDisp &= ~0x04;
    } else if ((change & 0x04) && !(*tireDisp & 0x04)) {
        ReqMoney(playerID, 3, ChangeWheelHeight(playerID, REAR_RIGHT) * 10.0f, 0);
        *tireDisp |= 0x04;
    }
    if (touch & 0x08) {
        *tireDisp &= ~0x08;
    } else if ((change & 0x08) && !(*tireDisp & 0x08)) {
        ReqMoney(playerID, 2, ChangeWheelHeight(playerID, REAR_LEFT) * 10.0f, 0);
        *tireDisp |= 0x08;
    }
}

/*
================
set_gameresult

Hands the points over to the screen of the results, and which special tricks are left
================
*/
static void set_gameresult(void)
{
    StRESULTIF *rif;

    tGame_status.dance_point_1P = tDanceCtrl.dance_point1;
    tGame_status.dance_point_2P = tDanceCtrl.dance_point2;
    TableInterface_SetPoint(0, tDanceCtrl.dance_point1);
    TableInterface_SetPoint(1, tDanceCtrl.dance_point2);
    rif = TableInterface_Result();
    rif->p1RearLeft = rif->p1FrontLeft = 0;
    if (tDispInfo.item1[0] == 1) {
        rif->p1FrontLeft = 1;
    }
    if (tDispInfo.item1[1] == 1) {
        rif->p1RearLeft = 1;
    }
    rif->p2RearLeft = rif->p2FrontLeft = 0;
    if (tDispInfo.item2[0] == 1) {
        rif->p2FrontLeft = 1;
    }
    if (tDispInfo.item2[1] == 1) {
        rif->p2RearLeft = 1;
    }
}

/*
================
set_game_carset

Puts the cars on the stage and prepares their models and effects
================
*/
static void set_game_carset(void)
{
    reset_carobj();
    BedDance_GameInit_ExCarRoutine(0, &tSG_Car);
    BedDance_GameInit_ExCarInitAutopilot(0, &tSG_BG, obj_p1);
    BedDance_CarViewSetting(0, 27);
    if (BedDance_RegistPlayerNum() >= 2) {
        BedDance_GameInit_ExCarRoutine(1, &tSG_Car2);
        BedDance_GameInit_ExCarInitAutopilot(1, &tSG_BG, obj_p2);
    }
    BedDance_CarViewSetting(1, 27);
    SG_calcPreset(&tSG_Car);
    SG_calcPreset(&tSG_Car2);
    SG_calcPreset(&tSG_BG);
    SG_calcPreset(&tSG_Parts);
    Efx_Car_init(&tSG_Car, &tSG_Car2);
}

static int sixcount = 0;
static int sixcount_offset = 0;

/*
================
Flash_Draw

Lets a camera of the audience flash every few seconds
================
*/
static void Flash_Draw(void)
{
    if ((pDefaultGC->fw.counter & 0x3C) == 60) {
        sixcount++;
        if (sixcount > sixcount_offset + 12) {
            ReqFlashLauncher(128, 6);
            sixcount = 0;
            sixcount_offset = RndGen() & 0x0C;
        }
    }
}

/*
================
DanceConsole_Display

Draws the players' names, points and batteries while a round is played or its points are added up, but not during a special trick
================
*/
static void DanceConsole_Display(void)
{
    int isSpecial;
    int temp;

    isSpecial = 0;
    switch (tOrder.sub_mode) {
    case GAME_CTRL_PLAY:
    case GAME_CTRL_TRANSFORMRESULT:
        if (tDanceCtrl.effectStop != 1) {
            ViewDanceDisplay = 1;
            break;
        }
    default:
        ViewDanceDisplay = 0;
        break;
    }
    if (ViewDanceDisplay == 1) {
        switch (tDanceCtrl.play_mode) {
        default:
            isSpecial = 0;
            break;
        case PERF_DANCEEVENT_TRANSFORM:
        case PERF_DANCEEVENT_FRONTDANCE:
        case PERF_DANCEEVENT_BEDDANCE:
            temp = tDispInfo.item1[0] + tDispInfo.item1[1];
            temp += tDispInfo.item2[0];
            temp += tDispInfo.item2[1];
            isSpecial = temp > 0;
            break;
        }
    }
    PF_DanceDisp(&tDispInfo, isSpecial, ViewDanceDisplay);
}

/*
================
game_draw

Draws the display, the stage and the cars. While a special trick is shown only the car that does it is there.
================
*/
static void game_draw(void)
{
    int is1PDraw;
    int is2PDraw;

    is1PDraw = 0;
    is2PDraw = 0;
    DanceConsole_Display();
    if (tDanceCtrl.effectStop) {
        SG_draw(&tSG_Waza, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
    }
    if (!tDanceCtrl.effectStop) {
        is1PDraw = 1;
        is2PDraw = 1;
    } else {
        if (tDanceCtrl.effectPlayer == 0) {
            is1PDraw = 1;
        } else if (tDanceCtrl.effectPlayer == 1) {
            if (BedDance_RegistPlayerNum() >= 2) {
                is2PDraw = 1;
            }
        }
    }
    if (is1PDraw) {
        SG_draw(&tSG_Car, &pDefaultGC->view_clip, tConfig.DrawEventColi, 8);
        CustomTire_disp(&tCtmTire_1P);
    }
    if (is2PDraw) {
        SG_draw(&tSG_Car2, &pDefaultGC->view_clip, tConfig.DrawEventColi, 8);
    }
    SG_draw(&tSG_BG, &pDefaultGC->view_clip, tConfig.DrawEventColi, 1);
    if (is1PDraw) {
        SG_draw_shadow(&tSG_Car, &pDefaultGC->view_clip);
    }
    if (is2PDraw) {
        SG_draw_shadow(&tSG_Car2, &pDefaultGC->view_clip);
    }
    TableInterface_DoLensFlare();
}

/*
================
game_DispInfo_Init

Fills in what the display of the two players shows at the start of a stage
================
*/
static void game_DispInfo_Init(StLevelData *pLevel)
{
    tDanceCtrl.round_max = pLevel->roundMax;
    tDanceCtrl.hop_hi_p1 = tDanceCtrl.hop_hi_p2 = 0;
    tDispInfo.name1 = TableInterface_TeamName(0);
    tDispInfo.point1 = &tDanceCtrl.dance_point1;
    tDispInfo.battery1 = GameCarCtrl_GetCurrentBattery(0);
    tDispInfo.battery_max1 = GameCarCtrl_GetMaxBattery(0);
    tDispInfo.damage1 = GameCarCtrl_GetCurrentDamage(0);
    tDispInfo.damage_max1 = GameCarCtrl_GetMaxDamage(0);
    tDispInfo.item1[0] = tDispInfo.item1[1] = 0;
    if (TableInterface_Parts_SpecialParts(0, 0) != GT_RESOURCE_SPECIAL_NONE) {
        tDispInfo.item1[0] = 1;
    }
    if (TableInterface_Parts_SpecialParts(0, 1) != GT_RESOURCE_SPECIAL_NONE) {
        tDispInfo.item1[1] = 1;
    }
    tDispInfo.name2 = TableInterface_TeamName(1);
    tDispInfo.point2 = &tDanceCtrl.dance_point2;
    tDispInfo.battery2 = GameCarCtrl_GetCurrentBattery(1);
    tDispInfo.battery_max2 = GameCarCtrl_GetMaxBattery(1);
    tDispInfo.damage2 = GameCarCtrl_GetCurrentDamage(1);
    tDispInfo.damage_max2 = GameCarCtrl_GetMaxDamage(1);
    tDispInfo.item2[0] = tDispInfo.item2[1] = 0;
    if (TableInterface_Parts_SpecialParts(1, 0) != GT_RESOURCE_SPECIAL_NONE) {
        tDispInfo.item2[0] = 1;
    }
    if (TableInterface_Parts_SpecialParts(1, 1) != GT_RESOURCE_SPECIAL_NONE) {
        tDispInfo.item2[1] = 1;
    }
    tDispInfo.time = (pLevel->round[tDanceCtrl.round].time - tDanceCtrl.time) / 60;
}

/*
================
Sound_Init

Loads the sounds of the game
================
*/
static void Sound_Init(void)
{
    OpenGameSePachage();
    OpenGameSndManager();
}

/*
================
Dance_GameMode1

Runs the dancing game: sets everything up, draws one picture after another until the main mode changes, and clears everything away.
================
*/
void Dance_GameMode1(void)
{
    StLevelData *pLevel;
    int mode;

    mode = tOrder.main_mode;
    CheckCarAction_Setup();
    SubModeWorkInit();
    sceGsSyncV(0);
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    TableInterface_ResetResultCarMax();
    TableInterface_SetResultStatus(0);
    BedDance_GameInit();
    BedDance_GameInit_PlayerRegist(2);
    game_init_data();
    memset(&tDanceCtrl, 0, sizeof(tDanceCtrl));
    pLevel = SelectGameTable();
    pDefaultGC->camera.viewangle = 1.1f;
    DanceCameraInit();
    game_DispInfo_Init(pLevel);
    PF_reset(&tDispInfo);
    EfxStage_create(&tEfx, &tSG_BG, &tSG_AA);
    Dragon_init();
    Waza_init();
    set_round_5game();
    set_game_carset();
    game_ctrl_play_5game_careffect_init();
    Bot_Init();
    Sound_Init();
    Framework_setup(&pDefaultGC->fw);
    Framework_setBGCOL(&pDefaultGC->fw, 0, 0, 0);
    EfxStage_ReqAnim(&tEfx, 0, 0, 30);
    PlayGameStream(0x3F12);
    pEvHelp = ReqHelpDisp(roundDisplayList[0].string, roundDisplayList[0].item, 4, 0);
    pEvHelp->stay_mode = 1;
    pEvHelp->pad_mode = 0;
    Bot_Target(&tDanceCtrl.play_mode, GetCarObject(0), &tDanceCtrl.dance_point1, GetCarObject(1), &tDanceCtrl.dance_point2);
    while (mode == tOrder.main_mode) {
        tSubWork.val[4] = 0;
        GC_frameStart(pDefaultGC);
        FP_frame_init();
        Monitor_CarStatus(0);
        Monitor_CarStatus(1);
        (*gamectrl_jump[tOrder.sub_mode])();
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 50000.0f);
        if (!gPause) {
            BedDance_GameState();
            BedDance_CommonView();
            CallTransformSound(0);
            CallTransformSound(1);
            if (!tDanceCtrl.effectStop) {
                CallTransformActuator(0);
                CallTransformActuator(1);
            }
        } else {
            MC_clear();
        }
        Flash_Draw();
        EfxStage_randamAnim(&tEfx, 0);
        game_draw();
        tDispInfo.damage1 = GameCarCtrl_GetCurrentDamage(0);
        tDispInfo.battery1 = GameCarCtrl_GetCurrentBattery(0);
        if (BedDance_RegistPlayerNum() >= 2) {
            tDispInfo.damage2 = GameCarCtrl_GetCurrentDamage(1);
            tDispInfo.battery2 = GameCarCtrl_GetCurrentBattery(1);
        }
        MC_main();
        Event();
        ExGameSndManager();
        GC_frameEnd(pDefaultGC);
    }
    Bot_Delete();
    CloseAllSnd();
    CloseGameSndManager();
    set_gameresult();
    EfxStage_destroy(&tEfx);
    Pad_setAct(0, 0, 0, 0);
    Pad_setAct(1, 0, 0, 0);
    BedDance_Delete();
    SG_destroy(&tSG_Waza);
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
    gPause = 0;
    CheckCarAction_Delete();
}

/*
================
Dance_GameMode_DebugSetting

Gives both cars certain special tricks, for tests. Nothing in the game calls it.
================
*/
void Dance_GameMode_DebugSetting(void)
{
    StPARTSIF *pif;

    pif = TableInterface_Parts(TableInterface_Car(0));
    pif->frontSpecial = GT_RESOURCE_SPECIAL_ITALY;
    pif->rearSpecial = GT_RESOURCE_SPECIAL_STORMSTEAM;
    pif = TableInterface_Parts(TableInterface_Car(1));
    pif->frontSpecial = GT_RESOURCE_SPECIAL_ITALY;
    pif->rearSpecial = GT_RESOURCE_SPECIAL_STORMSTEAM;
}

/*
================
Dance_GameMode

The main mode of the dancing game
================
*/
void Dance_GameMode(void)
{
    Dance_GameMode1();
}
