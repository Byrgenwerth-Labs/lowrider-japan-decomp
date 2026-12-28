// option.c -- the options: vibration, and the volume of everything, of the music and of the other sounds.

#include "common.h"

static void option_job(void);

void (*option_jump[])() = { cmn_fadein_wait, option_job, cmn_fadeout_wait };
static int menu_mode;
static int volume;
static int viberation;
static int is_stereo;
static int vol_bgm;
static int vol_se;

/*
================
option_init

Copies the settings. What is changed counts only when it is confirmed.
================
*/
void option_init(void)
{
    menu_mode = 0;
    viberation = tTitleSaveGame.config.useVibe;
    volume = tTitleSaveGame.config.Master_Volume;
    is_stereo = tTitleSaveGame.config.IsStereo;
    vol_se = tTitleSaveGame.config.SE_Volume;
    vol_bgm = tTitleSaveGame.config.Music_Volume;
}

char str_vibe[2][16] = {
    "VIBRATION OFF",
    "VIBRATION ON"
};

u_char col[2][4] = {
    { 64, 64, 32 },
    { 110, 110, 60 }
};

u_char col2[2][4] = {
    { 44, 44, 44 },
    { 100, 100, 100 }
};

/*
================
option_disp

Writes the four lines, the chosen one in another colour and each twice, the second time larger and darker, and a line that swings from side to side
================
*/
void option_disp(void)
{
    static float optcnt = 0.0f;
    char tmp[64];
    int vv;
    int xofs;

    FP_frame_init();

    if (menu_mode == 0) {
        vv = 1;
    } else {
        vv = 0;
    }
    PF_printCenter(0, -30, str_vibe[viberation], 0.63f, col[vv][0], col[vv][1], col[vv][2], 128, -1);
    PF_printCenter(-1, -32, str_vibe[viberation], 0.66f, col[vv][0] >> 1, col[vv][1] >> 1, col[vv][2] >> 1, 128, -1);

    if (menu_mode == 1) {
        vv = 1;
    } else {
        vv = 0;
    }
    sprintf(tmp, "SOUND VOLUME %d", volume);
    PF_printCenter(0, -10, tmp, 0.63f, col[vv][0], col[vv][1], col[vv][2], 128, -1);
    PF_printCenter(0, -10, tmp, 0.66f, col[vv][0] >> 1, col[vv][1] >> 1, col[vv][2] >> 1, 128, -1);

    if (menu_mode == 2) {
        vv = 1;
    } else {
        vv = 0;
    }
    sprintf(tmp, "BGM VOLUME %d", vol_bgm);
    PF_printCenter(0, 10, tmp, 0.63f, col[vv][0], col[vv][1], col[vv][2], 128, -1);
    PF_printCenter(1, 11, tmp, 0.66f, col[vv][0] >> 1, col[vv][1] >> 1, col[vv][2] >> 1, 128, -1);

    if (menu_mode == 3) {
        vv = 1;
    } else {
        vv = 0;
    }
    sprintf(tmp, "SE VOLUME %d", vol_se);
    PF_printCenter(0, 30, tmp, 0.63f, col[vv][0], col[vv][1], col[vv][2], 128, -1);
    PF_printCenter(2, 32, tmp, 0.66f, col[vv][0] >> 1, col[vv][1] >> 1, col[vv][2] >> 1, 128, -1);

    optcnt += 0.02f;
    if (optcnt > PI) {
        optcnt -= PI * 2.0f;
    }
    xofs = sinf(optcnt) * 40.0f;
    vv = 1;
    sprintf(tmp, "PRESS _ TO APPROVAL CREDIT");
    vv = 1;
    PF_printCenter(xofs, 80, tmp, 0.45f, col2[vv][0], col2[vv][1], col2[vv][2], 128, 0);
    PF_printCenter(xofs + 2, 80, tmp, 0.45f, col2[vv][0] >> 1, col2[vv][1] >> 1, col2[vv][2] >> 1, 128, 0);
    option_bgDisp(64);
    return;
}

/*
================
option_job

Reads the pad. Circle or cross keeps the settings, triangle gives the old ones back, square keeps them and shows the list of shops. The volumes are
heard at once.
================
*/
static void option_job(void)
{
    if (trg1 & SCE_PADRleft) {
        PlaySndVOICE(0x3F00);
        tTitleSaveGame.config.useVibe = viberation;
        tTitleSaveGame.config.Master_Volume = volume;
        tTitleSaveGame.config.IsStereo = is_stereo;
        tTitleSaveGame.config.SE_Volume = vol_se;
        tTitleSaveGame.config.Music_Volume = vol_bgm;
        SetStereoMixing(tTitleSaveGame.config.IsStereo);
        SetMasterVolume(tTitleSaveGame.config.Master_Volume * 16383 / 20);
        SetBaseSeVolume(tTitleSaveGame.config.SE_Volume * 4096 / 20);
        SetBaseBgmVolume(tTitleSaveGame.config.Music_Volume * 4096 / 20);
        cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_SHOPLIST);
        return;
    }
    if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
        PlaySndVOICE(0x3F00);
        tTitleSaveGame.config.useVibe = viberation;
        tTitleSaveGame.config.Master_Volume = volume;
        tTitleSaveGame.config.IsStereo = is_stereo;
        tTitleSaveGame.config.SE_Volume = vol_se;
        tTitleSaveGame.config.Music_Volume = vol_bgm;
        SetStereoMixing(tTitleSaveGame.config.IsStereo);
        SetMasterVolume(tTitleSaveGame.config.Master_Volume * 16383 / 20);
        SetBaseSeVolume(tTitleSaveGame.config.SE_Volume * 4096 / 20);
        SetBaseBgmVolume(tTitleSaveGame.config.Music_Volume * 4096 / 20);
        cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_MENUSEL);
        return;
    }
    if (trg1 & SCE_PADRup) {
        PlaySndVOICE(0x3F00);
        cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_MENUSEL);
        SetStereoMixing(tTitleSaveGame.config.IsStereo);
        SetMasterVolume(tTitleSaveGame.config.Master_Volume * 16383 / 20);
        SetBaseSeVolume(tTitleSaveGame.config.SE_Volume * 4096 / 20);
        SetBaseBgmVolume(tTitleSaveGame.config.Music_Volume * 4096 / 20);
        return;
    }

    if (trg1 & (SCE_PADLup | SCE_PADLdown)) {
        PlaySndVOICE(0x3F01);
    }
    menu_mode = Pad_selUD(trg1, menu_mode, 0, 3);
    switch (menu_mode) {
    case 0:
        viberation = Pad_selLR(trg1, viberation, 0, 1);
        if (trg1 & (SCE_PADLright | SCE_PADLleft)) {
            PlaySndVOICE(0x3F01);
        }
        break;
    case 1:
        volume = Pad_selLR(trx1, volume, 0, 20);
        if (trx1 & (SCE_PADLright | SCE_PADLleft)) {
            PlaySndVOICE(0x3F01);
            SetMasterVolume(volume * 16383 / 20);
        }
        break;
    case 2:
        vol_bgm = Pad_selLR(trx1, vol_bgm, 0, 20);
        if (trx1 & (SCE_PADLright | SCE_PADLleft)) {
            PlaySndVOICE(0x3F01);
            SetBaseBgmVolume(vol_bgm * 4096 / 20);
        }
        break;
    case 3:
        vol_se = Pad_selLR(trx1, vol_se, 0, 20);
        if (trx1 & (SCE_PADLright | SCE_PADLleft)) {
            PlaySndVOICE(0x3F01);
            SetBaseSeVolume(vol_se * 4096 / 20);
        }
        break;
    }
}

/*
================
Md_option_menu

The mode kMD_CONFIG. The pictures are those of the main menu, which keeps them in memory.
================
*/
void Md_option_menu(void)
{
    int mode;

    mode = tOrder.main_mode;
    SubModeWorkInit();
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    fbsave_init();
    fbsave_create(512, 224);
    Framework_setup(&pDefaultGC->fw);
    Framework_setBGCOL(&pDefaultGC->fw, 0, 0, 0);
    option_init();
    sceGsSyncV(0);
    OpenPlayWaitSndBGM(0x3F02);
    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        CmnSprt_frame_init();
        (*option_jump[tOrder.sub_mode])();
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 50000.0f);
        option_disp();
        Event();
        GC_frameEnd(pDefaultGC);
    }
    fbsave_destroy();
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
    tTitleSaveGame.from_mode = kMD_CONFIG;
    fbsave_destroy();
    PauseSndBGM();
    sceGsSyncV(0);
}
