// 4nameinp.c -- the player types the name of his team, up to eleven letters, before the story begins.

#include "common.h"

char *fontLen[4][21] = {
    { "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "1", "2", "3", "4", "5", ".", " " },
    {
        "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z", " ", "-", "6", "7", "8", "9", "0", "\177", " "
    },
    {
        "a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "\204", "\205", "\206", "\207",
        "\210", ":", " "
    },
    {
        "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z", " ", "&", "\211", "\212", "\213", "\214",
        "\215", "'", " "
    }
};
void (*nameEntry_JmpTbl[])() = { cmn_fadein_wait, name_entry_menu, cmn_fadeout_wait };
int numSelect;
int dis_x;
int dis_y;
int name_len;
int input_len;
int maneSelX;
int fontSelX;
int fontSelY;
int nameLen_left;
int nameSelBlink;
int blinkAdd;

/*
================
name_entry_init
================
*/
void name_entry_init(void)
{
    nameLen_left = -96;
    fontSelX = -176;
    fontSelY = 40;
    dis_y = 0;
    dis_x = 0;
    input_len = 0;
    name_len = 0;
    nameSelBlink = 128;
    blinkAdd = 1;
    memset(tTitleSaveGame.club_name, 0, 12);
}

/*
================
name_entry_menu

Reads the pad. The field below the four rows of letters, `dis_y` 4, ends it. Triangle takes a letter out, L1 and R1 move the cursor, START goes to the
field. Without a name the team is called LOW RIDER.
================
*/
void name_entry_menu(void)
{
    int ii;
    char tmp[2];

    if (dis_y != 4) {
        dis_x = Pad_selLR(trx1, dis_x, 0, 19);
    }
    if (dis_x < 7 || dis_x > 13) {
        dis_y = Pad_selUD(trx1, dis_y, 0, 3);
    } else {
        dis_y = Pad_selUD(trx1, dis_y, 0, 4);
    }

    if (trx1 & (SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft)) {
        PlaySndVOICE(0x3F01);
    } else if ((trg1 & SCE_PADRup) && dis_y != 4) {
        PlaySndVOICE(0x3F00);
        for (ii = name_len; ii < 11; ii++) {
            tTitleSaveGame.club_name[ii] = tTitleSaveGame.club_name[ii + 1];
        }
        tTitleSaveGame.club_name[11] = '\0';
        if (name_len-- <= 0) {
            name_len = 0;
        }
        if (input_len-- <= 0) {
            input_len = 0;
        }
    } else if ((trg1 & SCE_PADL1) && dis_y != 4) {
        PlaySndVOICE(0x3F00);
        if (name_len-- <= 0) {
            name_len = 0;
        }
    } else if ((trg1 & SCE_PADR1) && name_len < input_len && dis_y != 4) {
        PlaySndVOICE(0x3F00);
        if (tTitleSaveGame.club_name[name_len] == '\0') {
            tTitleSaveGame.club_name[name_len] = ' ';
        }
        if (name_len++ >= 11) {
            name_len = 11;
        }
    } else if (trg1 & SCE_PADstart) {
        if (tTitleSaveGame.club_name[0] == '\0') {
            strcpy(tTitleSaveGame.club_name, "LOW RIDER");
            name_len = 9;
            input_len = 9;
        }
        dis_x = 10;
        dis_y = 4;
    } else if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
        if (dis_y == 4) {
            if (tTitleSaveGame.club_name[0] == '\0') {
                strcpy(tTitleSaveGame.club_name, "LOW RIDER");
                name_len = 9;
                input_len = 9;
            }
            PlaySndVOICE(0x3F00);
            tTitleSaveGame.from_mode = kMD_NAMEENTRY;
            cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_HOME);
        } else {
            PlaySndVOICE(0x3F00);
            strcpy(tmp, fontLen[dis_y][dis_x]);
            tTitleSaveGame.club_name[name_len] = tmp[0];
            input_len++;
            if (name_len++ >= 11) {
                name_len = 11;
                input_len = 11;
                tTitleSaveGame.club_name[12] = '\0';    // BUG: behind its end, in the first byte of enemy_name
                dis_x = 10;
                dis_y = 4;
            }
        }
    }
}

/*
================
name_entry_disp

Draws the letters in three blocks of seven, the frame around the chosen one, the name, and the cursor below it, which blinks
================
*/
void name_entry_disp(void)
{
    int ww;
    int hh;
    int xx;
    int yy;
    StSprite *ptSprit;

    Fix_selFont(128, 1);
    ww = Fix_getFontW();
    hh = Fix_getFontH() - 2;
    for (yy = 0; yy < 2; yy++) {
        for (xx = 0; xx < 7; xx++) {
            Fix_put(xx * ww - 174, yy * hh + 40, fontLen[yy][xx]);
            Fix_put(xx * ww - 46, yy * hh + 40, fontLen[yy][xx + 7]);
            Fix_put(xx * ww + 82, yy * hh + 40, fontLen[yy][xx + 14]);

            Fix_put(xx * ww - 174, yy * hh + 76, fontLen[yy + 2][xx]);
            Fix_put(xx * ww - 46, yy * hh + 76, fontLen[yy + 2][xx + 7]);
            Fix_put(xx * ww + 82, yy * hh + 76, fontLen[yy + 2][xx + 14]);
        }
    }

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, 64, 0, 1);
    if (dis_y == 4) {
        Sprite_setUV(ptSprit, 96, 384, 159, 407);
    } else {
        Sprite_setUV(ptSprit, 32, 384, 95, 407);
    }
    Sprite_setRect(ptSprit, -32, 18, 64, 24);
    Sprite_setZ(ptSprit, 300000);
    Sprite_entry(ptSprit);

    if (dis_y != 4) {
        ptSprit = CmnSprt_get();
        fontSelX = dis_x * 16 + dis_x / 7 * 16 - 176;
        fontSelY = dis_y * 14 + dis_y / 2 * 8 + 40;
        Sprite_initEz(ptSprit, 64, 0, 2);
        Sprite_setUV(ptSprit, 0, 383, 20, 403);
        Sprite_setRect(ptSprit, fontSelX, fontSelY - 1, 20, 20);
        Sprite_setAlpha(ptSprit, nameSelBlink);
        Sprite_setZ(ptSprit, 300000);
        Sprite_entryZSort(ptSprit);
    }

    if (dis_y != 4) {
        nameSelBlink += blinkAdd;
        if (nameSelBlink > 128) {
            nameSelBlink = 128;
            blinkAdd = -blinkAdd;
        }
        if (nameSelBlink < 64) {
            nameSelBlink = 64;
            blinkAdd = -blinkAdd;
        }
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, -1, -1, 2);
        Sprite_setRGBA(ptSprit, 128, 0, 0, 64);
        Sprite_setAlpha(ptSprit, nameSelBlink);
        Sprite_setRect(ptSprit, nameLen_left + name_len * ww, -11, 16, 5);
        Sprite_setZ(ptSprit, 300000);
        Sprite_entry(ptSprit);
    }

    for (xx = 0; xx < 12; xx++) {
        Fix_print(nameLen_left + xx * ww, -20, "%c", tTitleSaveGame.club_name[xx]);
    }

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, 64, 0, 1);
    Sprite_setUV(ptSprit, 0, 0, 511, 358);
    Sprite_setRect(ptSprit, -256, -112, 512, 448);
    Sprite_setZ(ptSprit, 0);
    Sprite_entry(ptSprit);

    help_put(NULL, "Decision", NULL);
}

/*
================
nameEntry_mode

The mode kMD_NAMEENTRY
================
*/
void nameEntry_mode(void)
{
    int mode;

    mode = tOrder.main_mode;
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Screen_init(&pDefaultGC->screen, pDefaultGC->fb.ww, pDefaultGC->fb.hh);
    SubModeWorkInit();
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    Image_addPackedMPic(kFN_MPIC_NMINP_P64, 64, 0, 0);
    name_entry_init();
    OpenPlayWaitSndBGM(0x3F04);
    Framework_setup(&pDefaultGC->fw);
    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 5000.0f);
        CmnSprt_frame_init();
        (*nameEntry_JmpTbl[tOrder.sub_mode])();
        name_entry_disp();
        Event();
        GC_frameEnd(pDefaultGC);
    }
    Fix_selFont(128, 0);
    PauseSndBGM();
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
    Image_deleteGroup(64);
}
