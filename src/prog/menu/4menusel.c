// 4menusel.c -- what comes from the start of the program to the main menu: the question about the memory card, the maker's logo, the opening film,
// the title, the demonstration, and the menu: story, arcade and options, and for the story a new game, going on, and loading.

#include "common.h"

int ENUM_MAINMENU[] = { kMD_GLDCARSEL, kMD_PLAYSEL, kMD_CONFIG };
int SINARIO_TBL[] = { kMD_GLDCARSEL, kMD_HOME, kMD_FILELOAD };
static int menuSel = 0;
StTexture menuImage[2][3] = {
    {
        { 0, 0, 256, 40, 64, 1 },
        { 0, 40, 256, 40, 64, 1 },
        { 0, 80, 256, 40, 64, 1 }
    },
    {
        { 0, 120, 256, 40, 64, 1 },
        { 0, 160, 256, 40, 64, 1 },
        { 0, 200, 256, 40, 64, 1 }
    }
};
void (*memory_chk_JmpTbl[])() = { cmn_fadein_wait, memoryCardCheck_menu, cmn_fadeout_wait };
void (*maker_logo_JmpTbl[])() = { maker_logo_setup, cmn_fadein_wait, maker_logo_menu, cmn_fadeout_wait };
void (*opening_JmpTbl[])() = { cmn_fadein_wait, opening_pad, cmn_fadeout_wait };
void (*title_JmpTbl[])() = { title_fadein_wait, title_job, title_fadeout_wait };
void (*menuSel_JmpTbl[])() = { cmn_fadein_wait, main_menu, sinario_menu, cmn_fadeout_wait };
int gAdverFlag;
int logo_x;
int logo_y;
int menuFade[3];
int DemoTimerCnt;
int memChkMsg_nb;
StNbReadSgFile tNbSG_Car;
StNbReadSgFile tNbSG_Car2;
StNbReadSgFile tNbSG_BG;
StNbReadSgFile tNbSG_AA;
StNbReadSgFile tNbSG_Mural;
StNbReadSgFile tNbSG_SidePnt;
StNbReadSgFile tNbSG_Parts;
static StLOOPTIMER *StLoopTimer;
int IsMenuMode;
static StSprite Sprt;
static StSprite SprtWhite;
StIpuStream tIpu_bg;

/*
================
loopTimer_init

Goes over to `mode` after `time` frames
================
*/
void loopTimer_init(int time, int mode)
{
    StLoopTimer = (StLOOPTIMER *) Event_request(sizeof(StLOOPTIMER), Ev_TimerCnt, 0x8000);    // BUG: not tested for NULL
    StLoopTimer->timerCnt = time;
    StLoopTimer->next_mode = mode;
}

/*
================
Ev_TimerCnt
================
*/
void Ev_TimerCnt(StLOOPTIMER *ltimer)
{
    if (ltimer->timerCnt-- < 0) {
        ltimer->eve.flag = 0;
        cmn_fadeOut_submode(tOrder.sub_mode + 1, StLoopTimer->next_mode);
    }
}

/*
================
memoryCardCheck_menu

Two questions, `memChkMsg_nb` 0 and 1. Any button leaves the first; in the second circle goes on and cross goes back.
================
*/
void memoryCardCheck_menu(void)
{
    if (memChkMsg_nb == 0) {
        if (trg1 == 0) {
            return;
        }
        memChkMsg_nb = 1;
        PlaySndVOICE(0x3F00);
        return;
    }
    if (memChkMsg_nb == 1) {
        if (trg1 & SCE_PADRright) {
            PlaySndVOICE(0x3F00);
            cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_MAKER_LOGO);
            return;
        }
        if (trg1 & SCE_PADRdown) {
            PlaySndVOICE(0x3F00);
            memChkMsg_nb = 0;
        }
    }
}

/*
================
memChkMsg_disp

Writes the message: without a memory card nothing can be saved, and then, whether to go on like this
================
*/
void memChkMsg_disp(void)
{
    Fix_setZ(1);
    switch (memChkMsg_nb) {
    case 0:
        Kanji_print(-240, 80, "メモリーカードが差されていないと、ゲームの途中経過を");
        Kanji_print(-240, 90, "セーブできません。（空き容量は？？？ＫＢ必要です。）");
        break;
    case 1:
        Kanji_print(-240, 80, "このままゲームを進めますか？");
        Fix_selFont(128, 1);
        Fix_put(0, 80, "(\x80:YES/\x83:NO)");
        break;
    }
}

/*
================
maker_logo_setup

The logo stands for 300 frames
================
*/
void maker_logo_setup(void)
{
    tOrder.sub_mode++;
    loopTimer_init(300, kMD_OPENING);
}

/*
================
maker_logo_menu

Circle ends the logo earlier
================
*/
void maker_logo_menu(void)
{
    if (trg1 & SCE_PADRright) {
        StLoopTimer->eve.flag = 0;
        cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_OPENING);
    }
}

/*
================
opening_menu

Nothing in the game calls it
================
*/
void opening_menu(void)
{
    Pad_read();
    Event();
    (*opening_JmpTbl[tOrder.sub_mode])();
}

/*
================
opening_pad

The player of films calls it for each picture. Circle or cross ends the film.
================
*/
void opening_pad(void)
{
    Pad_read();
    Event();
    if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
        DemoTimerCnt = 0;
        RequestExitOfMovie();
        tOrder.main_mode = kMD_TITLE;
    }
}

/*
================
title_fadein_wait

Moves the camera to the title before the picture fades in
================
*/
void title_fadein_wait(void)
{
    if (pDefaultGC->camera.pos.z > -686.0f) {
        pDefaultGC->camera.pos.z -= 9.0f;
        return;
    }
    cmn_fadein_wait();
}

/*
================
title_fadeout_wait

Moves the camera away while the picture fades out
================
*/
void title_fadeout_wait(void)
{
    pDefaultGC->camera.pos.z += 18.0f;
    cmn_fadeout_wait();
}

/*
================
title_job

After a minute without a button the demonstration starts, circle goes to the main menu
================
*/
void title_job(void)
{
    if (!tSysFade.IsBlackFading) {
        if (snap_shot()) {
            return;
        }
        DemoTimerCnt++;
        if (DemoTimerCnt > 3600) {
            cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_DEMO);
        } else if (trg1 & SCE_PADRright) {
            PlaySndVOICE(0x3F00);
            cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_MENUSEL);
            gAdverFlag = 0;
        }
    }
}

/*
================
main_menu_init

Begins with the arcade, the second of the three
================
*/
void main_menu_init(void)
{
    menuSel = 1;
    IsMenuMode = 0;
    menuFade[0] = 64;
    menuFade[1] = 128;
    menuFade[2] = 64;
}

/*
================
main_menu

Reads the pad in the first menu: 0 the story, which has a menu of its own, 1 the arcade, 2 the options
================
*/
void main_menu(void)
{
    if (snap_shot()) {
        return;
    }
    menuSel = Pad_selUD(trg1, menuSel, 0, 2);
    if (trg1 & (SCE_PADLup | SCE_PADLdown)) {
        PlaySndVOICE(0x3F01);
    }
    if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
        PlaySndVOICE(0x3F00);
        tTitleSaveGame.main_game_mode = menuSel;
        if (menuSel == 0) {
            sinario_menu_setup();
        } else {
            tTitleSaveGame.main_game_mode = GT_GAMEMODE_ARCADE;
            cmn_fadeOut_submode(tOrder.sub_mode + 2, ENUM_MAINMENU[menuSel]);
        }
    }
}

/*
================
sinario_menu_setup
================
*/
void sinario_menu_setup(void)
{
    menuFade[0] = 128;
    menuFade[1] = 64;
    menuFade[2] = 64;
    IsMenuMode = 1;
    tOrder.sub_mode++;
}

/*
================
sinario_menu

Reads the pad in the menu of the story: 0 a new game, 1 going on, which is there only while a game is in memory, 2 loading. Triangle or square goes
back.
================
*/
void sinario_menu(void)
{
    if (snap_shot()) {
        return;
    }
    if (trg1 & SCE_PADLup) {
        PlaySndVOICE(0x3F01);
        menuSel--;
        if (menuSel == 1 && tTitleSaveGame.continu == 0) {
            menuSel--;
        }
        if (menuSel < 0) {
            menuSel = 0;
        }
    } else if (trg1 & SCE_PADLdown) {
        PlaySndVOICE(0x3F01);
        menuSel++;
        if (menuSel == 1 && tTitleSaveGame.continu == 0) {
            menuSel++;
        }
        if (menuSel > 2) {
            menuSel = 2;
        }
    }

    if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
        PlaySndVOICE(0x3F00);
        tTitleSaveGame.from_mode = kMD_MENUSEL;
        tTitleSaveGame.main_game_mode = GT_GAMEMODE_SCENARIO;
        if (SINARIO_TBL[menuSel] == kMD_FILELOAD) {
            tTitleSaveGame.now_mode = kMD_FILELOAD;
        } else {
            tTitleSaveGame.now_mode = 0;
        }
        if (SINARIO_TBL[menuSel] != kMD_HOME || tTitleSaveGame.continu) {
            cmn_fadeOut_submode(tOrder.sub_mode + 1, SINARIO_TBL[menuSel]);
        }
    } else if (trg1 & (SCE_PADRup | SCE_PADRleft)) {
        PlaySndVOICE(0x3F00);
        IsMenuMode = 0;
        tOrder.sub_mode -= 2;
        menuSel = 0;
    }
}

/*
================
option_bgDisp

Draws the background of the options, the picture of the menu in the brightness `alpha`, and the word for the options
================
*/
void option_bgDisp(int alpha)
{
    StSprite *ptSprit;
    int ii;

    for (ii = 0; ii < 40; ii++) {
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, 64, 0, 1);
        Sprite_setUV(ptSprit, 0, 0, 511, 447);
        Sprite_setRect(ptSprit, -256, -96, 512, 448);
        Sprite_setRGBA(ptSprit, alpha, alpha, alpha, alpha);
        Sprite_setZ(ptSprit, 0);
        Sprite_entry(ptSprit);
    }

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, 64, 1, 1);
    Sprite_setUV(ptSprit, menuImage[0][2].xx, menuImage[0][2].yy, menuImage[0][2].xx + menuImage[0][2].ww - 1,
            menuImage[0][2].yy + menuImage[0][2].hh - 1);
    Sprite_setRect(ptSprit, -303, -105, menuImage[0][2].ww, menuImage[0][2].hh);
    Sprite_setZ(ptSprit, 300000);
    Sprite_entry(ptSprit);
}

/*
================
memoryCardCheck_mode

The mode kMD_MEMORYCARD_CHECK
================
*/
void memoryCardCheck_mode(void)
{
    int mode;

    mode = tOrder.main_mode;
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Screen_init(&pDefaultGC->screen, pDefaultGC->fb.ww, pDefaultGC->fb.hh);
    SubModeWorkInit();
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    memChkMsg_nb = 0;
    Framework_setup(&pDefaultGC->fw);
    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 5000.0f);
        Event();
        (*memory_chk_JmpTbl[tOrder.sub_mode])();
        memChkMsg_disp();
        GC_frameEnd(pDefaultGC);
    }
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
}

/*
================
maker_logo_mode

The mode kMD_MAKER_LOGO: the logo on white
================
*/
void maker_logo_mode(void)
{
    int mode;

    mode = tOrder.main_mode;
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Screen_init(&pDefaultGC->screen, pDefaultGC->fb.ww, pDefaultGC->fb.hh);
    SubModeWorkInit();
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    Image_addPackedMPic(kFN_MPIC_MAKER_P64, 64, 0, 0);
    Framework_setup(&pDefaultGC->fw);
    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 5000.0f);
        Event();
        (*maker_logo_JmpTbl[tOrder.sub_mode])();
        Sprite_initEz(&Sprt, 64, 0, 1);
        logo_x = -256;
        logo_y = -64;
        Sprite_setRect_Ez(&Sprt, -256, -64);
        Sprite_entry(&Sprt);
        Sprite_initEz(&SprtWhite, -1, -1, 2);
        Sprite_setRGBA(&SprtWhite, 255, 255, 255, 255);
        Sprite_setRect(&SprtWhite, -320, -128, 640, 480);
        Sprite_entry(&SprtWhite);
        GC_frameEnd(pDefaultGC);
    }
    Image_deleteGroup(64);
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
}

/*
================
opening_mode

The mode kMD_OPENING: shows the film and goes on to the title
================
*/
void opening_mode(void)
{
    FileNumberToMovie(opening_pad, kFN_OPENING_PSS);
    tOrder.main_mode = kMD_TITLE;
}

/*
================
demo_mode

The mode kMD_DEMO: makes up a hopping match of the program against itself and goes on to loading it. After it comes the maker's logo again.
================
*/
void demo_mode(void)
{
    StCARIF *ptCarIf;
    StADVERTISEIF tAdver;
    int visiter_tbl[6] = { 
        kFN_BIGINER_VISITOR_BIN, kFN_BIGINER_VISITOR_BIN, kFN_MINER_VISITOR_BIN,
        kFN_MAJOR_VISITOR_BIN, kFN_SLUM_VISITOR_BIN, kFN_RADICAL_VISITOR_BIN
    };

    tAdver = CreateAdvertiseSet();
    tTitleSelect.car1 = GameTable_GetCarIDToCDImage(tAdver.p1_car);
    tTitleSelect.car1_color = GameTable_GetCarColorIDToCDImage(tAdver.p1_car, tAdver.p1_car_color);
    tTitleSelect.car2 = GameTable_GetCarIDToCDImage(tAdver.p2_car);
    tTitleSelect.car2_color = GameTable_GetCarColorIDToCDImage(tAdver.p2_car, tAdver.p2_car_color);
    tTitleSelect.stage = GameTable_GetCourseIDToCDImage(tAdver.course);
    tTitleSelect.visiter = visiter_tbl[GameTable_GetCourseIDToArea(tAdver.course)];
    tTitleSaveGame.main_game_mode = GT_GAMEMODE_ARCADE;
    tTitleSaveGame.arcade_select_game = GT_RESOURCE_ARCADE_GAMEPLAY_HOP;
    GameStatusToModeIF();

    ptCarIf = TableInterface_Car(0);
    ptCarIf->carID = tAdver.p1_car;
    ptCarIf->teamName = GameTable_GetCarName(ptCarIf->carID);
    ptCarIf->isCpu = 1;
    ptCarIf->carLevel = tAdver.p1_level;
    Debsel_setCarLevelToPartsIf(TableInterface_Parts(ptCarIf), tAdver.p1_level);

    ptCarIf = TableInterface_Car(1);
    ptCarIf->carID = tAdver.p2_car;
    ptCarIf->teamName = GameTable_GetCarName(ptCarIf->carID);
    ptCarIf->isCpu = 1;
    ptCarIf->carLevel = tAdver.p2_level;
    Debsel_setCarLevelToPartsIf(TableInterface_Parts(ptCarIf), tAdver.p2_level);

    GameCarCtrl_SetupBatteryDamage();
    SceneJmpLabel = kMD_ARCADE_HOP;
    tTitleSaveGame.main_game_mode = GT_GAMEMODE_ARCADE;
    tTitleSaveGame.game_after_return = kMD_MAKER_LOGO;
    tOrder.main_mode = kMD_LOADING;
    setAdvertiseParts();
    TableInterface_SetTweakData();
}

u_short title_movie[2] = { kFN_256X128_IPU, kFN_TAKE4_IPU };

/*
================
title_mode

The mode kMD_TITLE: a scene with a film on one of its objects, another one once the story has been won, and a light that goes round the title
================
*/
void title_mode(void)
{
    static float timer = 0.0f;
    int mode;
    int mv;

    mode = tOrder.main_mode;
    DemoTimerCnt = 0;
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    Screen_init(&pDefaultGC->screen, pDefaultGC->fb.ww, pDefaultGC->fb.hh);
    SG_read_init(&tSG_Menu, kFN_BG_TITLL_P64, 64, kFN_BG_TITLL_BIN);
    SG_setDefaultCamera(&tSG_Menu);
    pDefaultGC->camera.pos.z += 427.99997f;
    SetNLightCol(&pDefaultGC->light, 0, 0.3f, 0.3f, 0.3f);
    SetNLightCol(&pDefaultGC->light, 1, 0.0f, 0.0f, 0.0f);
    SetNLightCol(&pDefaultGC->light, 2, 0.0f, 0.0f, 0.0f);
    SetAmbient(&pDefaultGC->light, 0.2f, 0.2f, 0.2f, 1.0f);
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    SubModeWorkInit();
    mv = 0;
    if (tTitleSaveGame.golden_clear) {
        mv = 1;
    }
    IpuStream_open(&tIpu_bg, title_movie[mv], -256, -112, 0);
    tSG_Menu.obj[4].tex1_grp = tIpu_bg.tex_grp;
    tSG_Menu.obj[4].tex1_id = tIpu_bg.tex_id;
    IpuStream_start(&tIpu_bg);
    Framework_setup(&pDefaultGC->fw);
    sceGsSyncV(0);
    OpenPlayWaitSndBGM(0x3F00);
    sceGsSyncV(0);

    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 5000.0f);
        (*title_JmpTbl[tOrder.sub_mode])();
        Event();
        FS_eventCall();

        timer += PI / 120.0f;
        if (timer > PI) {
            timer -= PI * 2.0f;
        }
        pDefaultGC->light.ptPoint_light->fvCol[1] = pDefaultGC->light.ptPoint_light->fvCol[0] = 1.3f;
        pDefaultGC->light.ptPoint_light->fvCol[2] = 0.6f;
        pDefaultGC->light.ptPoint_light->fvCol[3] = 1.0f;
        pDefaultGC->light.ptPoint_light->fvPosition[0] = cosf(timer) * 240.0f;
        pDefaultGC->light.ptPoint_light->fvPosition[1] = -20.0f + sinf(timer) * 55.0f;
        pDefaultGC->light.ptPoint_light->fvPosition[2] = -15.0f;
        SG_draw(&tSG_Menu, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);

        if (tTitleSaveGame.golden_clear == 0) {
            if (pDefaultGC->fw.counter & 1) {
                IpuStream_decode(&tIpu_bg);
                IpuStream_decode_step2(&tIpu_bg);
                IpuStream_draw(&tIpu_bg);
            }
        } else {
            IpuStream_decode(&tIpu_bg);
            IpuStream_decode_step2(&tIpu_bg);
            IpuStream_draw(&tIpu_bg);
        }
        GC_frameEnd(pDefaultGC);
    }

    IpuStream_close(&tIpu_bg);
    SG_destroy(&tSG_Menu);
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
}

/*
================
menuSel_mode

The mode kMD_MENUSEL. The options use the menu's pictures as well, so they stay in memory on the way there and back.
================
*/
void menuSel_mode(void)
{
    int mode;

    mode = tOrder.main_mode;
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    SubModeWorkInit();
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Screen_init(&pDefaultGC->screen, pDefaultGC->fb.ww, pDefaultGC->fb.hh);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    main_menu_init();
    if (tTitleSaveGame.from_mode != kMD_CONFIG) {
        Image_addPackedMPic(kFN_MPIC_MENU_P64, 64, 0, 0);
    }
    tTitleSaveGame.from_mode = kMD_MENUSEL;
    OpenPlayWaitSndBGM(0x3F09);
    Framework_setup(&pDefaultGC->fw);
    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 5000.0f);
        CmnSprt_frame_init();
        (*menuSel_JmpTbl[tOrder.sub_mode])();
        FS_eventCall();
        Event();
        menuSel_disp();
        GC_frameEnd(pDefaultGC);
    }
    PauseSndBGM();
    if (ENUM_MAINMENU[menuSel] != kMD_CONFIG || tTitleSaveGame.main_game_mode == GT_GAMEMODE_SCENARIO) {
        Image_deleteGroup(64);
    } else {
        tTitleSaveGame.from_mode = 0;
    }
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
}
