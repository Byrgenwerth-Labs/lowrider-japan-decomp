// 4result.c -- the results: after a stage of the arcade with the question whether to go on, and in the story on the map, with the fans, the money and
// the friend's words

#include "common.h"

static void arcade_bg_setup(void);
static void game_countinu_disp(void);
static void gd_result_clear(void);
static void gd_result_value_jop_pre(void);
static void gd_result_event_job(void);
static void gd_result_value_jop_end(void);
static void gd_result_value_jop(void);
static void gd_result_resGame_msg(void);
static void gd_result_addItem_msg(void);
static void gd_result_bdyShow_intro(void);
static void gd_result_bdyShow_msg(void);
static void gd_result_end(void);

StResult_msg tGldRes_msg = {
    {
        { "やったぜ！俺達の勝ちだ！" },
        { "どうだ！思い知ったか！" },
        { "あははは、もっと強い奴はいないのか〜！" },
        { "やった勝ったぞ！さすが俺達だぜ！" },
        { "あはは！俺達って本当に強いぜ！" },
        { "おお！なかなかやるじゃんかよ！" }
    },
    { 1 },
    {
        {
            { "あまりＨＯＰしないって？", "あはは、初めはそんなもんだ！" }, { 1 },
            {
                "俺の勝ちだけど、まぁ初めはそんなもんだろう！",
                "慣れればもっと飛ぶようになるぜ！"
            },
            { 0 },
            { "おう！引き分けか！", "その調子でスイッチングをすれば上出来だ！" },
            { 3 }, { "どうした？調子でも悪いのか？" }, { 2 },
            { "ＢＯＤＹ　ＳＨＯＷメッセージ" }, { 1 }, { "パーツ追加メッセージ" }, { 1 },
            {
                { { "やるじゃないか！", "初めてにしては上出来のスイッチングだ！" }, { 1 } },
                { { "二回戦勝利コメント" }, { 1 } },
                { { "三回戦勝利コメント" }, { 1 } },
                { { "四回戦勝利コメント" }, { 1 } },
                { { "五回戦勝利コメント" }, { 1 } }
            }
        },
        {
            {
                "あはは！ギャラリーの前だと気持ちいいぜ！",
                "もっと派手にして注目浴びようぜ！"
            },
            { 1 }, { "負けちまったか！", "少しは手加減して欲しいよな・・・" }, { 2 },
            { "もう少しだったな！引き分けか〜。", "次は絶対決めてやるぜ！" }, { 3 },
            { "どうした？何か調子でも悪いのか？" }, { 2 },
            { "オイ！みろよ！ホットレッグスショーだぜ！", "俺達も見に行こうぜ！" },
            { 1 },
            {
                "おい、見ろよ！ここのＳＴＲＥＥＴじゃ",
                "俺達の顔を知らないヤツは誰も居ないぜ！", "しかもファンの子から",
                "クチコミ情報の手紙をもらっちまったぜ！",
                "最近ダウンタウンで人気のミューラルペイントが",
                "ＳＨＯＰに入荷したってよ！", "早速、ＳＨＯＰに行ってみようぜ！"
            },
            { 0, 1, 1, 3 },
            {
                { { "やったぜ！予選通過だぜ！", "この調子で次のバトルも頂くぜ！" }, { 1 } },
                {
                    {
                        "おい！また勝ったぞ！", "俺達スゲーぜ！次は決勝だ！気合が入るぜ！"
                    },
                    { 1 }
                },
                { { "やったぜ！俺達、優勝しちまったぜ！", "今日は最高の日だ！" }, { 1 } },
                { { "四回戦勝利コメント" }, { 1 } },
                { { "五回戦勝利コメント" }, { 1 } }
            }
        },
        {
            {
                "さすがダウンタウンだ！ボロボロの車じゃ",
                "都会は似合わない！もっとカッコよくしようぜ。"
            },
            { 1 }, { "くそっ！負けちまったか！" }, { 2 },
            { "あともう少しだったのになー！悔しいぜ！" }, { 3 },
            { "おい！なんだよ！途中で放棄するなよ！" }, { 2 },
            { "オイ！ホットレッグスショーだぜ！", "俺達も見に行こうぜ！" }, { 1 },
            {
                "やったぜ！ダウンタウンのＳＴＲＥＥＴで",
                "俺達の顔を知らないヤツは誰も居ないぜ！",
                "しかも、ファンから最近ベイサイドで人気の",
                "ホイール情報をＧＥＴしたぜ！", "早速、ＳＨＯＰに行ってみようぜ！"
            },
            { 1, 0, 3 },
            {
                { { "やったぜ！予選通過だ！", "このまま前に進むぜ！" }, { 1 } },
                { { "どうだ！俺達のスイッチングを見たか！", "次は決勝戦だ！" }, { 1 } },
                { { "ははは！俺達の実力を思い知ったか！" }, { 1 } },
                { { "四回戦勝利コメント" }, { 1 } },
                { { "五回戦勝利コメント" }, { 1 } }
            }
        },
        {
            {
                "ここは陽気なＳＴＲＥＥＴだな！",
                "ミーハーなカスタムの方がウケそうだ！"
            },
            { 1 }, { "なんてこった、俺達が負けてしまうなんて・・・" }, { 2 },
            { "引き分けか！もう少しだったのになー。" }, { 3 },
            { "おい！", "どうした？何か急用でもできたのか？" }, { 2 },
            { "オイ！ベイサイドのホットレッグスショーだぜ！", "俺達も見に行こうぜ！" },
            { 1 },
            {
                "ベイサイドで俺達は超人気者だぜ！",
                "海の似合うローライダーは俺達だけだ！",
                "しかも、ファンから最近スラムで人気の",
                "ミューラルペイントの情報をもらったぜ！",
                "早速、ＳＨＯＰに行ってみようぜ！"
            },
            { 1, 0, 3 },
            {
                { { "よし！予選通過だ！", "気を抜かずに次もいただくぜ！" }, { 1 } },
                {
                    {
                        "やったぜ！次は決勝戦だな！",
                        "オイ！あれ見ろよ！タウンカーが出てきたぜ！"
                    },
                    { 1 }
                },
                { { "やったぜ！俺達、最強だぜ！" }, { 1 } },
                { { "四回戦勝利コメント" }, { 1 } },
                { { "五回戦勝利コメント" }, { 1 } }
            }
        },
        {
            {
                "危ねえＳＴＲＥＥＴだ！",
                "中途半端なカスタムはヤバイことになる・・・",
                "マニアックなカスタムで", "やつらを認めさせるしかないな！"
            },
            { 1 }, { "負けちまったか！", "相手もかなりの凄腕だったな・・・" }, { 2 },
            { "互角だぜ！もう少しで勝てたのになー" }, { 3 },
            { "おいおい！最後までやろうぜ！" }, { 2 },
            { "オイ！マッチョマンショーだぜ！", "俺達も見に行こうぜ！" }, { 1 },
            {
                "スラムで顔がきくなんてサイコーだぜ！",
                "大きなツラでスラムを歩けるしな。", "さっきスラムのヤツらから",
                "最近人気のボディカラーの情報をもらったぜ！",
                "早速、ＳＨＯＰに行ってみようぜ！"
            },
            { 1, 0, 3 },
            {
                { { "よし！まずは予選通過だ！", "この調子で次も勝ちに行くぞ！" }, { 1 } },
                {
                    {
                        "なかなか手ごわい相手だったな。次は準決勝だ！",
                        "気合いれていくぞ！"
                    },
                    { 1 }
                },
                { { "やったぞ！次は決勝だ！", "このまま頂点を目指すぞ！" }, { 1 } },
                {
                    { "おい！俺達の勝ちだ！", "スラムで俺達の車を認めさせたんだぜ！" },
                    { 1 }
                },
                { { "五回戦勝利コメント" }, { 1 } }
            }
        },
        {
            { "さすがに派手なＳＴＲＥＥＴだ！", "ここで注目浴びて頂点を目指すぞ！" },
            { 1 },
            { "さすがにハイレベルなバトルだ！", "ちょっと油断すると負けちまう・・・" },
            { 2 }, { "あともう少しだったのに・・・", "次は絶対勝つぞ！" }, { 3 },
            { "おい！", "どうした？トイレに行きたいのか？" }, { 2 },
            { "オイ！本場ベガスのホットレッグスショーだぜ！", "さあ！見に行こうぜ！" },
            { 1 },
            {
                "やったな！", "俺達もついにＳＴＲＥＥＴキングの仲間入りだぜ！",
                "認められた証として、歴代ローライダー達の",
                "ミューラルペイント情報をもらったぜ！",
                "早速、ＳＨＯＰに行ってみようぜ！"
            },
            { 1, 0, 3 },
            {
                { { "さすが本場の大会だ！", "予選ですら決勝並のレベルだな！" }, { 1 } },
                { { "よし！俺達の勝ちだ！", "まだまだ上を目指すぞ！" }, { 1 } },
                { { "やったな！次が準決勝だ！", "ここで終わる訳にはいかないぜ！" }, { 1 } },
                { { "とうとうここまできたか！次は決勝戦だぜ！" }, { 1 } },
                { { "やったぞ！俺達が勝ったんだ！", "俺達、最高のコンビだぜ！" }, { 1 } }
            }
        }
    }
};
void (*gd_result_jump[])() = {
    cmn_fadein_wait, gd_result_value_jop_pre, gd_result_event_job, gd_result_value_jop, gd_result_value_jop_end,
    gd_result_clear, gd_result_resGame_msg, gd_result_addItem_msg, gd_result_bdyShow_intro, gd_result_bdyShow_msg,
    gd_result_end, cmn_fadeout_wait
};
void (*arcadeResult_JmpTbl[])() = {
    arcadeResult_set, cmn_fadein_wait, arcadeResult_valCount_pad, arcadeResult_resGame_pad, arcadeResult_end,
    cmn_fadeout_wait
};
StTexture tAResultBg = { 0, 0, 512, 448, 64, 0 };
StTexture tARPlayerPlate = { 0, 448, 90, 32, 64, 0 };
StTexture tARPlayerNb[3] = {
    { 0, 480, 32, 32, 64, 0 },
    { 32, 480, 32, 32, 64, 0 },
    { 96, 448, 64, 32, 64, 0 }
};
StTexture vsResPlate[4] = {
    { 0, 0, 256, 32, 64, 2 },
    { 0, 32, 256, 32, 64, 2 },
    { 0, 112, 256, 42, 64, 2 },
    { 0, 156, 256, 42, 64, 2 }
};
StTexture vsGameResPlate[2] = {
    { 0, 64, 256, 16, 64, 2 },
    { 0, 80, 256, 16, 64, 2 }
};
StTexture tExpPlate[2] = {
    { 0, 112, 80, 16, 64, 1 },
    { 80, 112, 80, 16, 64, 1 }
};
StPoint tAResultBg_pos = { -256, -112, 512, 448 };
StPoint tAResPlyPlt_pos[3] = {
    { -128, -100, 90, 32 },
    { 128, -100, 90, 32 },
    { 128, -100, 90, 32 }
};
StPoint tAResPlyNb_pos[3] = {
    { 0, -100, 32, 32 },
    { 0, -100, 32, 32 },
    { 128, -100, 64, 32 }
};
StPoint tVsRes_pos[2] = {
    { -128, -80, 256, 32 },
    { 128, -80, 256, 32 }
};
StPoint tAcdExp_pos[2] = {
    { -128, 90, 80, 16 },
    { 128, 90, 80, 16 }
};
StGDDisp tGDCtrl;
static int nextStage;
int result_1P;
int result_2P;
int thisLv;
int nextLv;
int result_1P_cnt;
int result_2P_cnt;
int resAdd_cnt;
int wideViewCnt;
int countinuCnt;
int mode_step;
int isArcadeGameEnd;
int aresultDisp_mode;
static StSpriteValue sprtSysVal_continu;
static StSpriteValue sprtSysVal_Exp;
int isMoney;
int totalMoney;
int dec_result_val;
int add_result_val;
int max_result_val;
int CalVal;
int isMessageDisp;
int isBobFaceLock;
int bdyshow_place;
enum { kGldRes_NonMsg = 0, kGldRes_Street = 1, kGldRes_Hop = 2, kGldRes_Dance = 3, kGldRes_Event = 4,
        kGldRes_BdyShow = 5, kGldRes_AddParts = 6 } gldResMsg_Plage;
int strbrink;
int strbrinkLoop;
int humanFade;
int TournamentNb;
int isStageClear;
enum { kANIM_NON = 0, kANIM_RESULTPLATEIN = 1, kANIM_RESULTPLATEOUT = 2, kANIM_CLEARSTAGEINIT = 3,
        kANIM_CLEARSTAGE = 4 } gldResPlace;
int animLoopCnt;
enum { kGLRESULT_NON = -1, kGLRESULT_STREET = 0, kGLRESULT_HOP = 1, kGLRESULT_DANCE = 2,
        kGLRESULT_EVENT = 3 } glResultDisp_num;

/*
================
arcade_bg_setup

Sets up the camera and the light for the arcade's results, and puts both cars into the picture
================
*/
static void arcade_bg_setup(void)
{
    cameraSetPos(&pDefaultGC->camera, -46.90891f, -766.3677f, -2562.4891f);
    pDefaultGC->camera.rot.x = -0.125432f;
    pDefaultGC->camera.rot.y = 0.008565f;
    pDefaultGC->camera.rot.z = -0.001813f;
    pDefaultGC->camera.rot.w = 0.991692f;
    pDefaultGC->camera.viewangle = 0.256f;

    SetNLight(&pDefaultGC->light, 0, 0.54f, 1.11f, 0.5f);
    SetNLightCol(&pDefaultGC->light, 0, 0.77f, 0.77f, 0.77f);
    SetAmbient(&pDefaultGC->light, 0.3f, 0.3f, 0.3f, 1.0f);
    pDefaultGC->vu1_setting.specular_rate = 0.6f;

    CarsCondition1P_init(&tSG_Car);
    CarsCondition1P_setPos(-2, GetCenterOffsetOfCarpar(GetCarParTable(TableInterface_CarID(0))), 160);
    CarsCondition1P_ex();
    if (tNbSG_Car2.progress) {
        CarsCondition2P_init(&tSG_Car2);
        CarsCondition2P_setPos(2, GetCenterOffsetOfCarpar(GetCarParTable(TableInterface_CarID(1))), 200);
        CarsCondition2P_ex();
    }
}

/*
================
arcadeResult_init

Sets the counters and the digits of the arcade's results to their first values
================
*/
void arcadeResult_init(void)
{
    result_2P_cnt = 0;
    result_1P_cnt = 0;
    resAdd_cnt = 1;
    wideViewCnt = 300;
    countinuCnt = 9999;
    aresultDisp_mode = 2;
    tTitleSaveGame.game_result = 1;
    nextStage = 0;
    isArcadeGameEnd = 0;
    sprtValue_initSys(&sprtSysVal_continu, 64, 1, 0, 96, 16, 16);
    sprtValue_initSys(&sprtSysVal_Exp, 64, 1, 0, 128, 24, 24);
}

/*
================
arcadeResult_set

Finds out who has won: 0 in `game_result` is a win, 1 a defeat, 2 a draw
================
*/
void arcadeResult_set(void)
{
    int winCnt;

    winCnt = getModeIfWinCount();
    thisLv = winCnt;
    result_1P = TableInterface_GetPoint(0);
    result_2P = TableInterface_GetPoint(1);
    if (tTitleSaveGame.arcade_vs_mode == 0) {
        if (TableInterface_GetResultStatus() == 0) {
            if (result_1P > result_2P) {
                winCnt++;
                tTitleSaveGame.game_result = 0;
                Arcade_LostResult_init();
                nextStage = 1;
            } else if (result_1P < result_2P) {
                tTitleSaveGame.game_result = 1;
                ArcadeLostAddCnt(tTitleSaveGame.arcade_select_game);
            } else {
                tTitleSaveGame.game_result = 2;
            }
        } else {
            tTitleSaveGame.game_result = 1;
        }
    } else if (tTitleSaveGame.arcade_vs_mode == 1) {
        if (TableInterface_GetResultStatus() != 0) {
            if (TableInterface_GetResultStatus() == 1) {
                tTitleSaveGame.game_result = 1;
            } else if (TableInterface_GetResultStatus() == 2) {
                tTitleSaveGame.game_result = 0;
            }
        } else if (result_1P > result_2P) {
            tTitleSaveGame.game_result = 0;
        } else if (result_1P < result_2P) {
            tTitleSaveGame.game_result = 1;
        } else {
            tTitleSaveGame.game_result = 2;
        }
    }
    setModeIfWinCount(winCnt);
    tOrder.sub_mode++;
}

/*
================
arcadeResult_valCount_pad

Counts the points of both cars up to their results, faster while circle or cross is down
================
*/
void arcadeResult_valCount_pad(void)
{
    if (pad1 & (SCE_PADRright | SCE_PADRdown) || pad2 & (SCE_PADRright | SCE_PADRdown)) {
        resAdd_cnt += 100;
    } else {
        resAdd_cnt = 1;
    }
    result_1P_cnt += resAdd_cnt;
    result_2P_cnt += resAdd_cnt;
    if (result_1P_cnt > result_1P) {
        result_1P_cnt = result_1P;
    }
    if (result_2P_cnt > result_2P) {
        result_2P_cnt = result_2P;
    }
    if (result_1P_cnt == result_1P && result_2P_cnt == result_2P) {
        aresultDisp_mode = 1;
        if (tTitleSaveGame.arcade_vs_mode == 0) {
            if (tTitleSaveGame.game_result == 0) {
                PlaySndVOICE(0x83F09);
            } else if (tTitleSaveGame.game_result == 1) {
                PlaySndVOICE(0x83F0A);
            }
        }
        tOrder.sub_mode++;
    }
}

/*
================
arcadeResult_resGame_pad

Lets the words of the result shrink to their size; after a defeat or a draw the question whether to go on comes next
================
*/
void arcadeResult_resGame_pad(void)
{
    if (pad1 & (SCE_PADRright | SCE_PADRdown) || pad2 & (SCE_PADRright | SCE_PADRdown)) {
        wideViewCnt -= 20;
    } else {
        wideViewCnt -= 10;
    }
    if (wideViewCnt <= 0) {
        wideViewCnt = 0;
        if (tTitleSaveGame.arcade_vs_mode == 0) {
            if (tTitleSaveGame.game_result & 3) {
                aresultDisp_mode = 0;
            }
        }
        tOrder.sub_mode++;
    }
}

static int gameJmpTbl[] = { kMD_ARCADE_HOP, kMD_ARCADE_DANCE, kMD_ARCADE_RADICAL, kMD_ARCADE_UNLIMITED };

static int gameOverWait = 0;

/*
================
arcadeResult_countinu_pad

Counts down while the player may go on: circle or cross plays the stage once more, triangle or square leaves. Afterwards the game is over.
================
*/
void arcadeResult_countinu_pad(void)
{
    if (pad1 & SCE_PADstart) {
        countinuCnt -= 100;
    } else {
        countinuCnt -= 10;
    }
    if (countinuCnt < 0) {
        countinuCnt = 0;
    }
    if (countinuCnt) {
        if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
            GameCarCtrl_SetupBatteryDamage();
            PlaySndVOICE(0x3F00);
            setFadeOutToLoading(gameJmpTbl[tTitleSaveGame.arcade_select_game]);
        } else if (trg1 & (SCE_PADRup | SCE_PADRleft)) {
            PlaySndVOICE(0x3F00);
            isArcadeGameEnd = 1;
            cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_PLAYSEL);
        }
    } else {
        if (gameOverWait == 0) {
            PlaySndVOICE(0x83F08);
        }
        if (gameOverWait > 120) {
            isArcadeGameEnd = 1;
            gameOverWait = 0;
            cmn_fadeOut_submode(5, kMD_MENUSEL);
            return;
        }
        gameOverWait++;
    }
}

/*
================
arcadeResult_end

Waits for a button and goes on: to the next stage, to the end of the arcade, or to the question whether to play again
================
*/
void arcadeResult_end(void)
{
    int winCnt = getModeIfWinCount();

    tTitleSaveGame.from_mode = kMD_ARCADE_RESULT;
    if (snap_shot()) {
        return;
    }
    switch (tTitleSaveGame.arcade_vs_mode) {
    case 0:
        if (tTitleSaveGame.game_result == 0) {
            if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
                PlaySndVOICE(0x3F00);
                if (winCnt > TableInterface_ArcadePlayMax(tTitleSaveGame.arcade_select_game)) {
                    isArcadeGameEnd = 1;
                    cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_ARCADE_ENDING);
                } else {
                    setFadeOutToLoading(gameJmpTbl[tTitleSaveGame.arcade_select_game]);
                }
            }
        } else {
            arcadeResult_countinu_pad();
        }
        break;
    case 1:
        if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
            PlaySndVOICE(0x3F00);
            isArcadeGameEnd = 1;
            cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_PLAYSEL);
        } else if (trg1 & (SCE_PADRup | SCE_PADRleft)) {
            isArcadeGameEnd = 1;
            PlaySndVOICE(0x3F00);
            cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_PLAYSEL);
        }
        break;
    }
}

/*
================
game_countinu_disp

Draws the question whether to go on, with its number that counts down
================
*/
static void game_countinu_disp(void)
{
    int val;
    StSprite *ptSprit;

    val = countinuCnt / 1000.0f;
    sprtValue_setZ(&sprtSysVal_continu, 310900);
    sprtValue_disp(&sprtSysVal_continu, val, 1, -8, -10);

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, 64, 1, 1);
    Sprite_setUV(ptSprit, 0, 0, 256, 96);
    Sprite_setRect(ptSprit, -128, -40, 256, 96);
    Sprite_setZ(ptSprit, 310800);
    Sprite_entry(ptSprit);
}

/*
================
arcadeResult_resGameDisp

Draws the words for the winner and for the loser, or one for a draw
================
*/
void arcadeResult_resGameDisp(void)
{
    int resPlt1P = 0;
    int resPlt2P = 0;
    StSprite *ptSprit;
    int xx;    // our name

    switch (tTitleSaveGame.game_result) {
    case 0:
        resPlt2P = 1;
        break;
    case 1:
        resPlt1P = 1;
        break;
    case 2:
        resPlt1P = resPlt2P = 2;
        break;
    }

    if (resPlt1P == 2) {
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, vsResPlate[resPlt1P].pic_group, vsResPlate[resPlt1P].pic, 1);
        Sprite_setUV(ptSprit, vsResPlate[resPlt1P].xx, vsResPlate[resPlt1P].yy, vsResPlate[resPlt1P].xx + vsResPlate[resPlt1P].ww,
                vsResPlate[resPlt1P].yy + vsResPlate[resPlt1P].hh);
        xx = -(tVsRes_pos[0].ww / 2) - wideViewCnt;
        Sprite_setRect(ptSprit, xx, tVsRes_pos[0].yy - wideViewCnt, tVsRes_pos[0].ww + wideViewCnt * 2, tVsRes_pos[0].hh + wideViewCnt * 2);
        Sprite_entry(ptSprit);
    } else {
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, vsResPlate[resPlt1P].pic_group, vsResPlate[resPlt1P].pic, 1);
        Sprite_setUV(ptSprit, vsResPlate[resPlt1P].xx, vsResPlate[resPlt1P].yy, vsResPlate[resPlt1P].xx + vsResPlate[resPlt1P].ww,
                vsResPlate[resPlt1P].yy + vsResPlate[resPlt1P].hh);
        xx = tVsRes_pos[0].xx - tVsRes_pos[0].ww / 2 - wideViewCnt;
        Sprite_setRect(ptSprit, xx, tVsRes_pos[0].yy - wideViewCnt, tVsRes_pos[0].ww + wideViewCnt * 2, tVsRes_pos[0].hh + wideViewCnt * 2);
        Sprite_entry(ptSprit);

        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, vsResPlate[resPlt2P].pic_group, vsResPlate[resPlt2P].pic, 1);
        Sprite_setUV(ptSprit, vsResPlate[resPlt2P].xx, vsResPlate[resPlt2P].yy, vsResPlate[resPlt2P].xx + vsResPlate[resPlt2P].ww,
                vsResPlate[resPlt2P].yy + vsResPlate[resPlt2P].hh);
        xx = tVsRes_pos[1].xx - tVsRes_pos[1].ww / 2 - wideViewCnt;
        Sprite_setRect(ptSprit, xx, tVsRes_pos[1].yy - wideViewCnt, tVsRes_pos[1].ww + wideViewCnt * 2, tVsRes_pos[1].hh + wideViewCnt * 2);
        Sprite_entry(ptSprit);
    }
}

float tt = 0.0f;

/*
================
arcadeResult_disp

Draws the arcade's results: both cars, their points and the words
================
*/
void arcadeResult_disp(void)
{
    int vsType;
    int xx;
    StSprite *ptSprit;

    switch (aresultDisp_mode) {
    case 0:
        game_countinu_disp();
    case 1:
        arcadeResult_resGameDisp();
    }

    getModeIfWinCount();

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tARPlayerPlate.pic_group, tARPlayerPlate.pic, 1);
    Sprite_setUV(ptSprit, tARPlayerPlate.xx, tARPlayerPlate.yy, tARPlayerPlate.xx + tARPlayerPlate.ww, tARPlayerPlate.yy + tARPlayerPlate.hh);
    xx = tAResPlyPlt_pos[0].xx - (tAResPlyPlt_pos[0].ww + tARPlayerNb[0].ww) / 2;
    Sprite_setRect(ptSprit, xx, tAResPlyPlt_pos[0].yy, tAResPlyPlt_pos[0].ww, tAResPlyPlt_pos[0].hh);
    Sprite_entry(ptSprit);

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tARPlayerNb[0].pic_group, tARPlayerNb[0].pic, 1);
    Sprite_setUV(ptSprit, tARPlayerNb[0].xx, tARPlayerNb[0].yy, tARPlayerNb[0].xx + tARPlayerNb[0].ww, tARPlayerNb[0].yy + tARPlayerNb[0].hh);
    xx += tAResPlyPlt_pos[0].ww;
    Sprite_setRect(ptSprit, xx, tAResPlyNb_pos[0].yy, tAResPlyNb_pos[0].ww, tAResPlyNb_pos[0].hh);
    Sprite_entry(ptSprit);

    if (tTitleSaveGame.arcade_vs_mode == 0) {
        ptSprit = CmnSprt_get();
        vsType = tTitleSaveGame.arcade_vs_mode;
        Sprite_initEz(ptSprit, tARPlayerNb[2].pic_group, tARPlayerNb[2].pic, 1);
        Sprite_setUV(ptSprit, tARPlayerNb[2].xx, tARPlayerNb[2].yy, tARPlayerNb[2].xx + tARPlayerNb[2].ww, tARPlayerNb[2].yy + tARPlayerNb[2].hh);
        xx = tAResPlyNb_pos[2].xx - tAResPlyNb_pos[2].ww / 2;
        Sprite_setRect(ptSprit, xx, tAResPlyNb_pos[2].yy, tARPlayerNb[2].ww, tARPlayerNb[2].hh);
        Sprite_entry(ptSprit);
    } else {
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tARPlayerPlate.pic_group, tARPlayerPlate.pic, 1);
        Sprite_setUV(ptSprit, tARPlayerPlate.xx, tARPlayerPlate.yy, tARPlayerPlate.xx + tARPlayerPlate.ww, tARPlayerPlate.yy + tARPlayerPlate.hh);
        xx = tAResPlyPlt_pos[1].xx - (tAResPlyPlt_pos[1].ww + tARPlayerNb[1].ww) / 2;
        Sprite_setRect(ptSprit, xx, tAResPlyPlt_pos[1].yy, tAResPlyPlt_pos[1].ww, tAResPlyPlt_pos[1].hh);
        Sprite_entry(ptSprit);

        ptSprit = CmnSprt_get();
        vsType = tTitleSaveGame.arcade_vs_mode;
        Sprite_initEz(ptSprit, tARPlayerNb[1].pic_group, tARPlayerNb[1].pic, 1);
        Sprite_setUV(ptSprit, tARPlayerNb[1].xx, tARPlayerNb[1].yy, tARPlayerNb[1].xx + tARPlayerNb[1].ww, tARPlayerNb[1].yy + tARPlayerNb[1].hh);
        xx += tAResPlyPlt_pos[1].ww;
        Sprite_setRect(ptSprit, xx, tAResPlyNb_pos[1].yy, tARPlayerNb[1].ww, tARPlayerNb[1].hh);
        Sprite_entry(ptSprit);
    }

    switch (tTitleSaveGame.arcade_select_game) {
    case GT_RESOURCE_ARCADE_GAMEPLAY_HOP:
        vsType = 1;
        break;
    case GT_RESOURCE_ARCADE_GAMEPLAY_DANCE:
    case GT_RESOURCE_ARCADE_GAMEPLAY_RADICAL:
    case GT_RESOURCE_ARCADE_GAMEPLAY_UNLIMITED:
        vsType = 0;
        break;
    }

    if (TableInterface_GetResultStatus() == 0) {
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tExpPlate[vsType].pic_group, tExpPlate[vsType].pic, 1);
        Sprite_setUV(ptSprit, tExpPlate[vsType].xx, tExpPlate[vsType].yy, tExpPlate[vsType].xx + tExpPlate[vsType].ww,
                tExpPlate[vsType].yy + tExpPlate[vsType].hh);
        Sprite_setRect(ptSprit, tAcdExp_pos[0].xx, tAcdExp_pos[0].yy, tAcdExp_pos[0].ww, tAcdExp_pos[0].hh);
        Sprite_entry(ptSprit);

        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tExpPlate[vsType].pic_group, tExpPlate[vsType].pic, 1);
        Sprite_setUV(ptSprit, tExpPlate[vsType].xx, tExpPlate[vsType].yy, tExpPlate[vsType].xx + tExpPlate[vsType].ww,
                tExpPlate[vsType].yy + tExpPlate[vsType].hh);
        Sprite_setRect(ptSprit, tAcdExp_pos[1].xx, tAcdExp_pos[1].yy, tAcdExp_pos[1].ww, tAcdExp_pos[1].hh);
        Sprite_entry(ptSprit);

        sprtValue_setZ(&sprtSysVal_Exp, 400);
        xx = tAcdExp_pos[0].xx - 20;
        sprtValue_disp(&sprtSysVal_Exp, result_1P_cnt, 4, xx, 85);
        xx = tAcdExp_pos[1].xx - 20;
        sprtValue_disp(&sprtSysVal_Exp, result_2P_cnt, 4, xx, 85);
    }

    SG_draw(&tSG_Car, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
    SG_draw(&tSG_Car2, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tAResultBg.pic_group, tAResultBg.pic, 1);
    // BUG: xx for yy in the last one. Both are 0
    Sprite_setUV(ptSprit, tAResultBg.xx, tAResultBg.yy, tAResultBg.xx + tAResultBg.ww, tAResultBg.xx + tAResultBg.hh);
    Sprite_setRect(ptSprit, tAResultBg_pos.xx, tAResultBg_pos.yy, tAResultBg_pos.ww, tAResultBg_pos.hh);
    Sprite_setRGBA(ptSprit, 64, 64, 64, 64);
    Sprite_setZ(ptSprit, 0);
    Sprite_entry(ptSprit);
}

/*
================
arcadeResult_mode

The arcade's results, from the first frame to the last
================
*/
void arcadeResult_mode(void)
{
    int mode;

    mode = tOrder.main_mode;
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Screen_init(&pDefaultGC->screen, pDefaultGC->fb.ww, pDefaultGC->fb.hh);
    SubModeWorkInit();
    ArcadeGameEndToUnNnecessitySG();
    Image_addPackedMPic(kFN_MPIC_ARESULT_P64, 64, 0, 0);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    arcade_bg_setup();
    arcadeResult_init();
    OpenWaitSndVOICE(8);
    OpenPlayWaitSndBGM(0x3F08);
    Framework_setup(&pDefaultGC->fw);
    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 500000.0f);
        CmnSprt_frame_init();
        (*arcadeResult_JmpTbl[tOrder.sub_mode])();
        Event();
        arcadeResult_disp();
        GC_frameEnd(pDefaultGC);
    }
    CloseAllSnd();
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
    Image_deleteGroup(64);
    if (isArcadeGameEnd != 0) {
        ArcadeGameEndCarSG_destroy();
    }
    if (nextStage == 1) {
        setArcadeNextGameData();
    }
}

static int msgCnt = 0;
static int msgLoopFlag = 0;
int winMsgNb = 0;

char str_stage[4][8] = {
    "STREET",
    "HOP",
    "DANCE",
    "EVENT"
};

int animClrStage = 0;
int animCnt = 0;
StTexture tHuman = { 368, 0, 40, 88, 70, 0 };

StTexture tClear[] = {
    { 368, 150, 55, 18, 70, 0 },
    { 368, 168, 55, 18, 70, 0 },
    { 423, 150, 55, 18, 70, 0 },
    { 423, 168, 55, 18, 70, 0 }
};

StTexture tHotLeg[2] = {
    { 368, 88, 132, 22, 70, 0 },
    { 368, 110, 132, 22, 70, 0 }
};

StTexture tHotLegIcon = { 408, 0, 104, 88, 70, 0 };

StTexture tGldResTitle = { 120, 472, 192, 40, 64, 1 };

StPoint tGldResTitle_pos = { -256, -110, 192, 40 };

static StPoint tClearCup_pos = { 0, 0, 48, 52 };

StPoint tHuman_pos = { 368, 0, 40, 88 };

StPoint tClear_pos = { 0, 0, 110, 36 };

StPoint tHotLeg_pos = { 0, 0, 132, 22 };

StPoint tHotLegIcon_pos = { 0, 0, 104, 88 };

/*
================
AddPartsEvent_Check

When everybody of an area is a fan of the player, the shop gets new parts: pictures, wheels or colours
================
*/
void AddPartsEvent_Check(int area_nb)
{
    if (tTitleSaveGame.addParts[area_nb] != 2 && area_nb != GT_RESOUTCE_AREA_TRANING) {
        if (GetTotalGalleryOfArea(area_nb) == GetTotalFansOfArea(area_nb)) {
            tTitleSaveGame.addParts[area_nb] = 1;
            switch (area_nb) {
            case GT_RESOURCE_AREA_BEGINER:
                tTitleSaveGame.tune_status.choice_mural[kMURAL_GIRL01] = 0;
                tTitleSaveGame.tune_status.choice_mural[kMURAL_DEMON03] = 0;
                tTitleSaveGame.tune_status.choice_mural[kMURAL_GIRL08] = 0;
                break;
            case GT_RESOURCE_AREA_MINOR:
                tTitleSaveGame.tune_status.choice_wheel[4] = 0;
                break;
            case GT_RESOURCE_AREA_MAJOR:
                tTitleSaveGame.tune_status.choice_mural[kMURAL_MARIA01] = 0;
                tTitleSaveGame.tune_status.choice_mural[kMURAL_MEN01] = 0;
                break;
            case GT_RESOURCE_AREA_SLUM:
                tTitleSaveGame.tune_status.choice_bdyClr[kBDYCLR_LIME] = 0;
                tTitleSaveGame.tune_status.choice_bdyClr[kBDYCLR_PURPLE] = 0;
                break;
            case GT_RESOURCE_AREA_RADICAL:
                tTitleSaveGame.tune_status.choice_mural[kMURAL_DEMON04] = 0;
                tTitleSaveGame.tune_status.choice_mural[kMURAL_GIRL03] = 0;
                tTitleSaveGame.tune_status.choice_mural[kMURAL_LANDSCA01] = 0;
                tTitleSaveGame.tune_status.choice_mural[kMURAL_PHOENIX01] = 0;
                break;
            }
        }
    }
}

/*
================
messageResult_disp

Shows the friend's words about the result
================
*/
void messageResult_disp(void)
{
    int area_nb = tTitleSaveGame.select_area;

    if (isMessageDisp == 1) {
        if (TableInterface_GetResultStatus() != 0) {
            msgLoopFlag = StringLen_disp(-130, 75, &tGldRes_msg.tResStage_msg[area_nb].flight_msg[msgCnt], 2);
        } else {
            switch (gldResMsg_Plage) {
            case kGldRes_Street:
                msgLoopFlag = StringLen_disp(-130, 75, &tGldRes_msg.tResStage_msg[area_nb].street_msg[msgCnt], 2);
                break;
            case kGldRes_Hop:
            case kGldRes_Dance:
                if (tTitleSaveGame.game_result == 0) {
                    msgLoopFlag = StringLen_disp(-130, 75, &tGldRes_msg.win_msg[winMsgNb][msgCnt], 2);
                } else {
                    msgLoopFlag = StringLen_disp(-130, 75, &tGldRes_msg.tResStage_msg[area_nb].lost_msg[msgCnt], 2);
                }
                break;
            case kGldRes_Event:
                if (tTitleSaveGame.game_result == 0) {
                    msgLoopFlag = StringLen_disp(-130, 75, &tGldRes_msg.tResStage_msg[area_nb].tEvent_mag[TournamentNb].event_msg[msgCnt], 2);
                } else {
                    msgLoopFlag = StringLen_disp(-130, 75, &tGldRes_msg.tResStage_msg[area_nb].lost_msg[msgCnt], 2);
                }
                break;
            case kGldRes_BdyShow:
                msgLoopFlag = StringLen_disp(-130, 75, &tGldRes_msg.tResStage_msg[area_nb].bdyShow_msg[msgCnt], 2);
                break;
            case kGldRes_AddParts:
                msgLoopFlag = StringLen_disp(-130, 75, &tGldRes_msg.tResStage_msg[area_nb].addParts_msg[msgCnt], 2);
                break;
            }
        }
    }
}

/*
================
goldenResult_resWakuDisp

Draws the dark band behind the numbers; it opens and closes
================
*/
void goldenResult_resWakuDisp(void)
{
    int aaa;
    int ii;
    StSprite *spr;
    int yy;
    float rag;    // our name
    int num = tGDCtrl.result_bg_disp * 340 / 100;    // our name

    for (ii = 0; ii < num; ii++) {
        rag = ii * PI / num;
        aaa = sinf(rag) * 128.0f;
        aaa = abs(aaa);
        if (aaa > 80) {
            aaa = 80;
        }
        spr = FP_getSpr();
        Sprite_initEz(spr, -1, -1, 2);
        if (tOrder.sub_mode == kGD_RESULT_VALUE_JOB_END) {
            yy = (ii >> 1) - (num >> 1) + 80;
        } else {
            yy = (ii >> 1) - 90;
        }
        Sprite_setRect(spr, -256, yy, 512, 2);
        Sprite_setRGBA(spr, 32, 32, 32, aaa);
        Sprite_setZ(spr, 311000);
        Sprite_entryZSort(spr);
    }
}

/*
================
goldenResult_disp

Draws the map with its areas behind the results
================
*/
void goldenResult_disp(void)
{
    StSprite *ptSprit;
    int xx;
    int yy;
    int ii;
    int area_nb = tTitleSaveGame.select_area;

    areaMap_stageDisp(area_nb, tTitleSaveGame.select_stage);

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tAreaMapMsg.pic_group, tAreaMapMsg.pic, 1);
    Sprite_setUV(ptSprit, tAreaMapMsg.xx, tAreaMapMsg.yy, tAreaMapMsg.xx + tAreaMapMsg.ww, tAreaMapMsg.yy + tAreaMapMsg.hh);
    Sprite_setRect(ptSprit, tCeilMask_pos.xx, tCeilMask_pos.yy, tCeilMask_pos.ww, tCeilMask_pos.hh);
    Sprite_setZ(ptSprit, 1000);
    Sprite_entry(ptSprit);

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tAreaMap.pic_group, tAreaMap.pic, 1);
    Sprite_setUV(ptSprit, tAreaMap.xx, tAreaMap.yy, tAreaMap.xx + tAreaMap.ww, tAreaMap.yy + tAreaMap.hh);
    Sprite_setRect(ptSprit, tAreaMap_pos.xx, tAreaMap_pos.yy, tAreaMap_pos.ww, tAreaMap_pos.hh);
    Sprite_setZ(ptSprit, 500);
    Sprite_setRGBA(ptSprit, areaMap_fade, areaMap_fade, areaMap_fade, areaMap_fade);
    Sprite_entry(ptSprit);

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tAreaMapMsg.pic_group, tAreaMapMsg.pic, 1);
    Sprite_setUV(ptSprit, tAreaMapMsg.xx, tAreaMapMsg.yy, tAreaMapMsg.xx + tAreaMapMsg.ww, tAreaMapMsg.yy + tAreaMapMsg.hh);
    Sprite_setRect(ptSprit, tMsg_pos.xx, tMsg_pos.yy, tMsg_pos.ww, tMsg_pos.hh);
    Sprite_setZ(ptSprit, 1000);
    Sprite_entry(ptSprit);

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tGldResTitle.pic_group, tGldResTitle.pic, 1);
    Sprite_setUV(ptSprit, tGldResTitle.xx, tGldResTitle.yy, tGldResTitle.xx + tGldResTitle.ww, tGldResTitle.yy + tGldResTitle.hh);
    Sprite_setRect(ptSprit, tGldResTitle_pos.xx, tGldResTitle_pos.yy, tGldResTitle_pos.ww, tGldResTitle_pos.hh);
    Sprite_setZ(ptSprit, 1100);
    Sprite_entry(ptSprit);

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tAreaName[area_nb].pic_group, tAreaName[area_nb].pic, 1);
    Sprite_setUV(ptSprit, tAreaName[area_nb].xx, tAreaName[area_nb].yy, tAreaName[area_nb].xx + tAreaName[area_nb].ww,
            tAreaName[area_nb].yy + tAreaName[area_nb].hh);
    Sprite_setRect(ptSprit, tAreaName_pos[area_nb].xx, tAreaName_pos[area_nb].yy, tAreaName_pos[area_nb].ww, tAreaName_pos[area_nb].hh);
    Sprite_setZ(ptSprit, 1100);
    Sprite_setAlpha(ptSprit, 63);
    Sprite_entryZSort(ptSprit);

    for (ii = min_area_num; ii < max_area_num; ii++) {
        xx = tAreaMap_pos.xx + tAreaIcon_pos[ii].xx - tAreaIcon_pos[ii].ww / 2;
        yy = tAreaMap_pos.yy + tAreaIcon_pos[ii].yy / 2 - tAreaIcon_pos[ii].hh / 4;
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tAreaIcon[ii].pic_group, tAreaIcon[ii].pic, 1);
        Sprite_setUV(ptSprit, tAreaIcon[ii].xx, tAreaIcon[ii].yy, tAreaIcon[ii].xx + tAreaIcon[ii].ww - 1, tAreaIcon[ii].yy + tAreaIcon[ii].hh - 1);
        Sprite_setRect(ptSprit, xx, yy, tAreaIcon_pos[ii].ww, tAreaIcon_pos[ii].hh);
        Sprite_setRGBA(ptSprit, areaIconAlpha[ii], areaIconAlpha[ii], areaIconAlpha[ii], areaIconAlpha[ii]);
        Sprite_setZ(ptSprit, 500);
        Sprite_setAlpha(ptSprit, 63);
        Sprite_entryZSort(ptSprit);
    }
}

/*
================
getGldResBobFace_id

Which face the friend makes for his words
================
*/
int getGldResBobFace_id(void)
{
    int face_id = 0;
    int area_nb = tTitleSaveGame.select_area;

    if (isBobFaceLock) {
        return 0;
    }

    switch (gldResMsg_Plage) {
    case kGldRes_Street:
        face_id = tGldRes_msg.tResStage_msg[area_nb].street_bobFace_tbl[msgCnt >> 1];
        break;
    case kGldRes_Hop:
    case kGldRes_Dance:
        if (tTitleSaveGame.game_result == 0) {
            face_id = tGldRes_msg.win_bobFace_tbl[msgCnt >> 1];
        } else {
            face_id = tGldRes_msg.tResStage_msg[area_nb].lost_bobFace_tbl[msgCnt >> 1];
        }
        break;
    case kGldRes_Event:
        if (tTitleSaveGame.game_result == 0) {
            face_id = tGldRes_msg.tResStage_msg[area_nb].tEvent_mag[TournamentNb].event_BobFace_tbl[msgCnt >> 1];
        } else {
            face_id = tGldRes_msg.tResStage_msg[area_nb].lost_bobFace_tbl[msgCnt >> 1];
        }
        break;
    case kGldRes_BdyShow:
        face_id = tGldRes_msg.tResStage_msg[area_nb].bdyShow_bobFace_tbl[msgCnt >> 1];
        break;
    case kGldRes_AddParts:
        face_id = tGldRes_msg.tResStage_msg[area_nb].addParts_bobFace_tbl[msgCnt >> 1];
        break;
    }
    return face_id;
}

/*
================
goldenResult_stageClear_disp

Draws the cup and the moving sign on a stage that has just been won
================
*/
void goldenResult_stageClear_disp(void)
{
    StSprite *ptSprit;
    int xx;
    int yy;
    int area_nb = tTitleSaveGame.select_area;
    int stage_nb = tTitleSaveGame.select_stage;
    int animNb;
    int ww;    // our name
    int hh;    // our name

    if (isStageClear) {
        xx = tStage_pos[area_nb][stage_nb].xx - tClearCup_pos.ww / 2;
        yy = tStage_pos[area_nb][stage_nb].yy - tClearCup_pos.hh / 4;
        ww = tClearCup_pos.ww;
        hh = tClearCup_pos.hh;
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tClearCup.pic_group, tClearCup.pic, 1);
        Sprite_setUV(ptSprit, tClearCup.xx, tClearCup.yy, tClearCup.xx + tClearCup.ww, tClearCup.yy + tClearCup.hh);
        Sprite_setRect(ptSprit, xx, yy, ww, hh);
        Sprite_setZ(ptSprit, 310010);
        Sprite_setAlpha(ptSprit, 63);
        Sprite_entryZSort(ptSprit);

        xx = tStage_pos[area_nb][stage_nb].xx - tClear_pos.ww / 2;
        yy = tStage_pos[area_nb][stage_nb].yy;
        ptSprit = CmnSprt_get();
        animNb = animCnt / 8.0f;
        Sprite_initEz(ptSprit, tClear[animNb].pic_group, tClear[animNb].pic, 1);
        Sprite_setUV(ptSprit, tClear[animNb].xx, tClear[animNb].yy, tClear[animNb].xx + tClear[animNb].ww - 1,
                tClear[animNb].yy + tClear[animNb].hh - 1);
        Sprite_setRect(ptSprit, xx, yy, tClear_pos.ww, tClear_pos.hh);
        Sprite_setZ(ptSprit, 310030);
        Sprite_setAlpha(ptSprit, 63);
        Sprite_entryZSort(ptSprit);
    }
}

/*
================
gldResDebug_pad

For tests: L1 makes a defeat of the result, R1 a victory. Nothing calls it.
================
*/
void gldResDebug_pad(void)
{
    if (trg1 & SCE_PADL1) {
        tTitleSaveGame.game_result = 1;
        return;
    }
    if (trg1 & SCE_PADR1) {
        tTitleSaveGame.game_result = 0;
    }
}

static int addCntWait = 0;
static int event_fanbonus_up[] = { 0, 62, 138, 223, 337, 491, 613 };

/*
================
gd_result_init

Reads the pictures of the map and sets everything of the story's results to its first value
================
*/
void gd_result_init(void)
{
    int ii;
    int val;

    OpenWaitSndVOICE(8);
    OpenPlayWaitSndBGM(0x3F0A);

    Image_addPackedMPic(kFN_MPIC_AREAMAP_P64, 64, 0, 0);
    Image_addPackedMPic(stageMap_tbl[tTitleSaveGame.select_area], 70, 0, 0);
    for (ii = 0; ii < 4; ii++) {
        tClear[ii].pic = tStageIcon[tTitleSaveGame.select_area][tTitleSaveGame.select_stage][0].pic;
    }

    isMessageDisp = 0;
    isBobFaceLock = 1;
    result_1P = 0;
    result_2P = 0;
    animClrStage = 0;
    animLoopCnt = 120;
    add_result_val = 0;
    dec_result_val = 0;
    max_result_val = 0;
    CalVal = 10;
    gldResMsg_Plage = kGldRes_NonMsg;
    msgCnt = 0;
    nextStage = 0;
    msgLoopFlag = 1;
    bdyshow_place = 0;

    strbrink = 0;
    strbrinkLoop = 120;
    humanFade = 0;

    tClearCup_pos.xx = 0;
    tClearCup_pos.ww = 0;
    tClearCup_pos.yy = 0;
    tClearCup_pos.hh = 0;

    tHotLegIcon_pos.xx = 0;
    tHotLegIcon_pos.ww = 0;
    addCntWait = 0;

    tCeilMask_pos.hh = 50;
    areaMap_fade = 64;
    isStageClear = 0;
    max_stage_num = getStageSel(tTitleSaveGame.select_area);
    min_area_num = getMinAreaSel();
    max_area_num = getMaxAreaSel();
    tAreaMap_pos.yy = getAreaMapScrollPos(tTitleSaveGame.select_area);
    TournamentNb = getModeIfWinCount();

    memset(&tGDCtrl, 0, sizeof(tGDCtrl));
    if (tTitleSaveGame.select_stage == GT_RESOURCE_SCENARIO_STAGE_EVENT) {
        if (GameTitle_ScenarioEventPlayNow() == GameTitle_ScenarioEventPlayMax()) {
            tGDCtrl.result_type = 4;
        } else {
            tGDCtrl.result_type = 3;
        }
        val = GameTitle_TotalFan() - GameTitle_BaseFan();
        if (val < 0) {
            val = 0;
        }
        tGDCtrl.add_p1 = val * 11 / 100 + event_fanbonus_up[tTitleSaveGame.select_area];
        val = GameTitle_TotalEnemyFan() - GameTitle_BaseFan();
        if (val < 0) {
            val = 0;
        }
        tGDCtrl.add_p2 = val * 11 / 100 + event_fanbonus_up[tTitleSaveGame.select_area];
        tGDCtrl.point_total1 = TableInterface_GetPoint(0);
        tGDCtrl.point_total2 = TableInterface_GetPoint(1);
    }
}

/*
================
goldenResult_decision

Finds out how a stage of the story ended, what the friend says about it, and what the player gets: money, or fans after driving through the street
================
*/
void goldenResult_decision(void)
{
    int winCnt = getModeIfWinCount();

    TournamentNb = winCnt;
    if (TableInterface_GetResultStatus() != 0) {
        add_result_val = tTitleSaveGame.money;
        dec_result_val = 0;
        max_result_val = tTitleSaveGame.money;
        if (tTitleSaveGame.select_stage == GT_RESOURCE_SCENARIO_STAGE_STREET) {
            dec_result_val = 0;
            add_result_val = tTitleSaveGame.fan;
            max_result_val = GetTotalFansOfBackArea(GT_RESOURCE_AREA_MAX);
            tTitleSaveGame.fan = GetTotalFansOfBackArea(GT_RESOURCE_AREA_MAX);
        }
        tTitleSaveGame.game_result = 1;
    } else {
        result_1P = TableInterface_GetPoint(0) + tGDCtrl.add_p1;
        result_2P = TableInterface_GetPoint(1) + tGDCtrl.add_p2;
        tTitleSaveGame.game_result = getGameResult(tTitleSaveGame.select_area, tTitleSaveGame.select_stage, result_1P, result_2P);
        switch (tTitleSaveGame.select_stage) {
        case GT_RESOURCE_SCENARIO_STAGE_STREET:
            if (tTitleSaveGame.game_result == 0) {
                AddPartsEvent_Check(tTitleSaveGame.select_area);
                isStageClear = 1;
                momentClearStageMapStatus(tTitleSaveGame.select_area, tTitleSaveGame.select_stage, isStageClear);
            }
            if (tTitleSaveGame.addParts[tTitleSaveGame.select_area] == 1) {
                gldResMsg_Plage = kGldRes_AddParts;
            } else {
                gldResMsg_Plage = kGldRes_Street;
            }
            break;
        case GT_RESOURCE_SCENARIO_STAGE_HOP:
            gldResMsg_Plage = kGldRes_Hop;
            if (tTitleSaveGame.game_result == 0) {
                isStageClear = 1;
                momentClearStageMapStatus(tTitleSaveGame.select_area, tTitleSaveGame.select_stage, isStageClear);
            }
            break;
        case GT_RESOURCE_SCENARIO_STAGE_DANCE:
            gldResMsg_Plage = kGldRes_Dance;
            if (tTitleSaveGame.game_result == 0) {
                isStageClear = 1;
                momentClearStageMapStatus(tTitleSaveGame.select_area, tTitleSaveGame.select_stage, isStageClear);
            }
            break;
        case GT_RESOURCE_SCENARIO_STAGE_EVENT:
            gldResMsg_Plage = kGldRes_Event;
            winCnt++;
            setModeIfWinCount(winCnt);
            if (tTitleSaveGame.game_result == 0) {
                if (getModeIfWinCount() >= TableInterface_ScenarioEventMax(tTitleSaveGame.select_area)) {
                    isStageClear = 1;
                    nextStage = 0;
                    if (TableInterface_IsBobEvent()) {
                        isStageClear = 0;
                    } else {
                        momentClearStageMapStatus(tTitleSaveGame.select_area, tTitleSaveGame.select_stage, isStageClear);
                        bodyshowIconClose();
                    }
                } else {
                    nextStage = 1;
                    isStageClear = 0;
                }
            } else {
                isStageClear = 0;
                nextStage = 0;
            }
            break;
        }

        add_result_val = tTitleSaveGame.money;
        dec_result_val = getResultMoney(tTitleSaveGame.game_result);
        max_result_val = tTitleSaveGame.money + getResultMoney(tTitleSaveGame.game_result);
        if (max_result_val > 9999999) {
            max_result_val = 9999999;
        }
        tTitleSaveGame.money += getResultMoney(tTitleSaveGame.game_result);
        if (tTitleSaveGame.money > 9999999) {
            tTitleSaveGame.money = 9999999;
        }

        if (tTitleSaveGame.select_stage == GT_RESOURCE_SCENARIO_STAGE_STREET) {
            dec_result_val = GetNewFansOfArea(tTitleSaveGame.select_area);
            add_result_val = tTitleSaveGame.fan;
            max_result_val = GetTotalFansOfBackArea(GT_RESOURCE_AREA_MAX);
            tTitleSaveGame.fan = GetTotalFansOfBackArea(GT_RESOURCE_AREA_MAX);
        }

        CalVal = dec_result_val / 5;
        if (CalVal == 0) {
            CalVal = 10;
        }
    }
}

/*
================
getResultMoney

The money for a result: all of it for a victory, which in an event is that of the last round, and a part of it for a defeat
================
*/
int getResultMoney(int game_result)
{
    int money = 0;

    if (tTitleSaveGame.select_stage == GT_RESOURCE_SCENARIO_STAGE_EVENT) {
        if (game_result == 1) {
            if (TableInterface_GetMoney()) {
                money = TableInterface_GetMoney() / 10 * getModeIfWinCount();
            }
        } else if (game_result != 0 || TableInterface_ScenarioEventMax(tTitleSaveGame.select_area) == getModeIfWinCount()) {
            money = TableInterface_GetMoney();
        }
    } else if (game_result == 0) {
        money = TableInterface_GetMoney();
    } else {
        money = TableInterface_GetMoney() / 10 * 2;
    }
    return money;
}

/*
================
gd_result_exit

Notes which stages and areas are done, and frees the pictures
================
*/
void gd_result_exit(void)
{
    StRESULTIF *ptResultIf;

    ptResultIf = TableInterface_Result();
    if (tTitleSaveGame.select_stage == GT_RESOURCE_SCENARIO_STAGE_EVENT) {
        ReleasePerformaceParts(ptResultIf->p1FrontLeft, ptResultIf->p1RearLeft);
    }
    setStageClearFlag(tTitleSaveGame.select_area, tTitleSaveGame.select_stage, tTitleSaveGame.game_result);
    setAreaClearFlag();
    Image_deleteGroup(70);
    Image_deleteGroup(64);
}

/*
================
gd_result_disp_bg

Draws everything behind the numbers of the results: the map, the friend and his words
================
*/
void gd_result_disp_bg(int mode)
{
    gd_result_bodyShow_disp();
    if (tOrder.sub_mode >= kGD_RESULT_CLEAR) {
        goldenResult_stageClear_disp();
    }
    goldenResult_disp();
    goldenResult_bobDisp();
    messageResult_disp();
}

/*
================
goldenResult_bobDisp

Draws the friend's face
================
*/
void goldenResult_bobDisp(void)
{
    int face_id = getGldResBobFace_id();
    StSprite *ptSprit = CmnSprt_get();

    Sprite_initEz(ptSprit, tBobFace[face_id].pic_group, tBobFace[face_id].pic, 2);
    Sprite_setUV(ptSprit, tBobFace[face_id].xx, tBobFace[face_id].yy, tBobFace[face_id].xx + tBobFace[face_id].ww - 1,
            tBobFace[face_id].yy + tBobFace[face_id].hh - 1);
    Sprite_setRect(ptSprit, tBobFace_pos[face_id].xx, tBobFace_pos[face_id].yy, tBobFace_pos[face_id].ww, tBobFace_pos[face_id].hh);
    Sprite_setZ(ptSprit, 315000);
    Sprite_setAlpha(ptSprit, 63);
    Sprite_entryZSort(ptSprit);
}

char resStr[3][12] = {
    "YOU WIN",
    "YOU LOST",
    "DRAW"
};

char resPoint[4][8] = {
    "FAN",
    "INCHI",
    "POINT",
    "POINT"
};

/*
================
gd_result_disp

Draws the story's results: the points of an event, or the fans and the money that count up
================
*/
void gd_result_disp(void)
{
    static int ttt = 0;
    int aa;

    FP_frame_init();
    goldenResult_resWakuDisp();
    Fix_selFont(128, 1);
    if (tGDCtrl.event_disp > 0) {
        ttt++;
        if (ttt < 0) {
            ttt = 0;
        }
        aa = tGDCtrl.event_disp * 127 / 128;
        Fix_setCol(147, 100, 32, aa);
        if (tGDCtrl.result_type == 4) {
            Fix_printCenter(10, -45, "EVENT FINAL");
        } else {
            Fix_printCenter(20, -45, "EVENT HEAT %d", GameTitle_ScenarioEventPlayNow());
        }
        Fix_setCol(127, 64, 32, aa);
        Fix_printCenter(0, -15, "VS");
        Fix_setCol(97, 107, 192, aa);
        Fix_printCenter(-135, -15, "%s", TableInterface_TeamName(0));
        Fix_printCenter(135, -15, "%s", TableInterface_TeamName(1));
        Fix_setCol(117, 117, 117, aa);
        Fix_printCenter(0, 0, "POINT");
        Fix_printCenter(0, 15, "FAN BONUS");
        Fix_printCenter(0, 30, "TOTAL");
        Fix_setCol(127, 127, 64, aa);
        Fix_printCenter(0, 0, "%5d               %5d", TableInterface_GetPoint(0), TableInterface_GetPoint(1));
        Fix_printCenter(0, 15, "%5d               %5d", tGDCtrl.add_p1, tGDCtrl.add_p2);
        Fix_printCenter(0, 30, "%5d               %5d", tGDCtrl.point_total1, tGDCtrl.point_total2);
        if (tGDCtrl.add_p1 == 0 && tGDCtrl.add_p2 == 0) {
            if (ttt & 8) {
                Fix_setCol(0, ttt & 0xFF, 128, 96);
            } else {
                Fix_setCol(128, 128, 0, 96);
            }
            if (tGDCtrl.point_total1 > tGDCtrl.point_total2) {
                Fix_printCenter(10, -25, "WIN          LOSE");
            } else if (tGDCtrl.point_total1 == tGDCtrl.point_total2) {
                Fix_printCenter(0, -25, "DRAW");
            } else {
                Fix_printCenter(10, -25, "LOSE          WIN");
            }
        }
    } else if (tGDCtrl.pnt_up_disp > 0) {
        aa = tGDCtrl.pnt_up_disp * 127 / 128;
        Fix_selFont(128, 1);
        Fix_setCol(32, 127, 32, aa);
        Fix_printCenter(0, -40, "%s RESULT", str_stage[tTitleSaveGame.select_stage]);
        if (tTitleSaveGame.select_stage == GT_RESOURCE_SCENARIO_STAGE_STREET) {
            if (tTitleSaveGame.select_area == GT_RESOUTCE_AREA_TRANING) {
                Fix_setCol(127, 127, 64, aa);
                Fix_printCenter(0, -10, "TOTAL PYLON %5d", GetTotalGalleryOfArea(tTitleSaveGame.select_area));
                Fix_printCenter(0, 5, "CLEAR PYLON %5d", GetNewFansOfArea(tTitleSaveGame.select_area));
            } else {
                Fix_setCol(127, 127, 64, aa);
                Fix_printCenter(0, -10, "TOTAL GALLERY %5d", GetTotalGalleryOfArea(tTitleSaveGame.select_area));
                Fix_printCenter(0, 5, "GET FAN       %5d", dec_result_val);
                Fix_printCenter(0, 20, "TOTAL FAN     %5d", add_result_val);
            }
        } else {
            Fix_setCol(127, 127, 64, aa);
            Fix_printCenter(0, -10, "%s %d %s", resStr[tTitleSaveGame.game_result], result_1P, resPoint[tTitleSaveGame.select_stage]);
            Fix_printCenter(0, 10, "GET MOENY   %d", dec_result_val);
            Fix_printCenter(0, 30, "TOTAL MONEY %d", add_result_val);
        }
    }
    gd_result_disp_bg(1);
}

/*
================
gd_result_clear

Lets the cup fly to a stage that has just been won
================
*/
static void gd_result_clear(void)
{
    if (isStageClear == 0) {
        tOrder.sub_mode++;
        return;
    }

    switch (animClrStage) {
    case 1:
        tClearCup_pos.xx = 400;
        tClearCup_pos.ww = 848;
        tClearCup_pos.yy = 400;
        tClearCup_pos.hh = 852;
        animClrStage = 2;
    case 2:
        tClearCup_pos.xx += 10;
        tClearCup_pos.ww -= 18;
        tClearCup_pos.yy += 10;
        tClearCup_pos.hh -= 18;
        if (tClearCup_pos.ww < 48) {
            tClearCup_pos.ww = 48;
        }
        if (tClearCup_pos.hh < 52) {
            tClearCup_pos.hh = 52;
        }
        if (tClearCup_pos.ww == 48 && tClearCup_pos.hh == 52) {
            tOrder.sub_mode++;
        }
    case 0:
        animCnt++;
        animCnt %= 32;
        animLoopCnt--;
        if (animLoopCnt == 0) {
            animClrStage++;
        }
        break;
    }
}

/*
================
gd_result_value_jop_pre

Opens the band behind the numbers, and leaves out the points when there are none
================
*/
static void gd_result_value_jop_pre(void)
{
    if (tGDCtrl.result_bg_disp < 100) {
        tGDCtrl.result_bg_disp += 5;
        if (tGDCtrl.result_bg_disp > 100) {
            tGDCtrl.result_bg_disp = 100;
        }
        return;
    }

    if (tGDCtrl.result_type == 3 || tGDCtrl.result_type == 4) {
        if (TableInterface_GetResultStatus() != 0) {
            tOrder.sub_mode += 2;
        } else {
            tOrder.sub_mode++;
        }
    } else {
        tOrder.sub_mode += 2;
    }
}

/*
================
gd_result_event_job

An event: adds the points for the fans to those of the stage, and waits for a button
================
*/
static void gd_result_event_job(void)
{
    if (tGDCtrl.event_disp < 100) {
        tGDCtrl.event_disp += 5;
    }
    if (tGDCtrl.event_calc_wait_timer < 100) {
        tGDCtrl.event_calc_wait_timer++;
        return;
    }

    if (tGDCtrl.add_p1 > 0) {
        if (tGDCtrl.add_p1 > 10) {
            tGDCtrl.add_p1 -= 10;
            tGDCtrl.point_total1 += 10;
        } else {
            tGDCtrl.point_total1 += tGDCtrl.add_p1;
            tGDCtrl.add_p1 = 0;
        }
    }
    if (tGDCtrl.add_p2 > 0) {
        if (tGDCtrl.add_p2 > 10) {
            tGDCtrl.add_p2 -= 10;
            tGDCtrl.point_total2 += 10;
        } else {
            tGDCtrl.point_total2 += tGDCtrl.add_p2;
            tGDCtrl.add_p2 = 0;
        }
    }

    if (tGDCtrl.add_p2 == 0) {
        if (tGDCtrl.event_disp_timer == 0) {
            isMessageDisp = 1;
            isBobFaceLock = 0;
            if (tTitleSaveGame.select_stage != GT_RESOURCE_SCENARIO_STAGE_STREET) {
                if (tTitleSaveGame.game_result == 0) {
                    PlaySndVOICE(0x83F09);
                } else {
                    PlaySndVOICE(0x83F0A);
                }
            }
        }
        tGDCtrl.event_disp_timer++;
        if (tGDCtrl.event_disp_timer > 900 || trg1 & (SCE_PADRright | SCE_PADRdown)) {
            tOrder.sub_mode++;
        }
    }
}

/*
================
gd_result_value_jop_end

Fades the numbers out and closes the band behind them
================
*/
static void gd_result_value_jop_end(void)
{
    if (tGDCtrl.pnt_up_disp > 0) {
        tGDCtrl.pnt_up_disp -= 5;
    }
    if (tGDCtrl.pnt_up_disp < 0) {
        tGDCtrl.pnt_up_disp = 0;
    }
    if (tGDCtrl.result_bg_disp > 0) {
        tGDCtrl.result_bg_disp -= 3;
        if (tGDCtrl.result_bg_disp < 0) {
            tGDCtrl.result_bg_disp = 0;
        }
    } else {
        tOrder.sub_mode++;
    }
}

/*
================
gd_result_value_jop

Counts the money or the fans into the player's own, faster while circle or cross is down
================
*/
static void gd_result_value_jop(void)
{
    if (tGDCtrl.event_disp > 0) {
        tGDCtrl.event_disp -= 5;
    } else {
        if (tGDCtrl.pnt_up_disp < 100) {
            tGDCtrl.pnt_up_disp += 5;
        }
        if (tGDCtrl.pnt_up_disp > 100) {
            tGDCtrl.pnt_up_disp = 100;
        }
    }

    if (tGDCtrl.pnt_up_disp >= 100) {
        addCntWait++;
    }
    if (addCntWait < 120) {
        if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
            addCntWait = 120;
        }
        return;
    }

    if (pad1 & (SCE_PADRright | SCE_PADRdown)) {
        if (tTitleSaveGame.select_stage == GT_RESOURCE_SCENARIO_STAGE_STREET) {
            CalVal = GetNewFansOfArea(tTitleSaveGame.select_area) / 20;
        } else {
            CalVal = TableInterface_GetMoney() / 20;
        }
        if (CalVal == 0) {
            CalVal = 10;
        }
    }
    dec_result_val -= CalVal;
    add_result_val += CalVal;
    if (dec_result_val < 0) {
        dec_result_val = 0;
    }
    if (add_result_val > max_result_val) {
        add_result_val = max_result_val;
    }
    if (dec_result_val == 0) {
        tGDCtrl.event_disp = 0;
        tOrder.sub_mode++;
        isMessageDisp = 1;
        isBobFaceLock = 0;
        if (tTitleSaveGame.select_stage != GT_RESOURCE_SCENARIO_STAGE_STREET && tTitleSaveGame.select_stage != GT_RESOURCE_SCENARIO_STAGE_EVENT) {
            if (tTitleSaveGame.game_result == 0) {
                PlaySndVOICE(0x83F09);
            } else {
                PlaySndVOICE(0x83F0A);
            }
        }
    }
}

/*
================
gd_result_resGame_msg

Goes through the friend's words, page by page, and on to what comes next: new parts, the body show, or the end
================
*/
static void gd_result_resGame_msg(void)
{
    if (tTitleSaveGame.addParts[tTitleSaveGame.select_area] == 1) {
        tOrder.sub_mode = kGD_RESULT_ADDITEM_MSG;
        msgCnt = 0;
    } else if (enter_wait(220, 95, trg1)) {
        if (msgLoopFlag) {
            msgCnt += 2;
        } else {
            msgLoopFlag = 1;
            switch (tTitleSaveGame.select_stage) {
            case GT_RESOURCE_SCENARIO_STAGE_EVENT:
                if (getModeIfWinCount() < TableInterface_ScenarioEventMax(tTitleSaveGame.select_area)) {
                    tOrder.sub_mode = kGD_RESULT_END;
                } else if (getModeIfWinCount() >= TableInterface_ScenarioEventMax(tTitleSaveGame.select_area) && tTitleSaveGame.game_result == 0) {
                    gldResMsg_Plage = kGldRes_NonMsg;
                    tOrder.sub_mode = kGD_RESULT_BDYSHOW_INTRO;
                } else {
                    tOrder.sub_mode = kGD_RESULT_END;
                }
                if (TableInterface_IsBobEvent()) {
                    tOrder.sub_mode = kGD_RESULT_END;
                }
                break;
            case GT_RESOURCE_SCENARIO_STAGE_STREET:
                tOrder.sub_mode = kGD_RESULT_END;
                break;
            case GT_RESOURCE_SCENARIO_STAGE_HOP:
            case GT_RESOURCE_SCENARIO_STAGE_DANCE:
                tOrder.sub_mode = kGD_RESULT_END;
                break;
            }
        }
    }
}

/*
================
gd_result_addItem_msg

The friend tells about the new parts in the shop
================
*/
static void gd_result_addItem_msg(void)
{
    gldResMsg_Plage = kGldRes_AddParts;
    if (enter_wait(220, 95, trg1)) {
        if (msgLoopFlag) {
            msgCnt += 2;
        } else {
            msgLoopFlag = 1;
            tOrder.sub_mode = kGD_RESULT_END;
            tTitleSaveGame.addParts[tTitleSaveGame.select_area] = 2;
        }
    }
}

/*
================
gd_result_bdyShow_intro

After an event has been won, the body show comes up on the map: its place blinks, its sign opens, and somebody appears
================
*/
static void gd_result_bdyShow_intro(void)
{
    switch (bdyshow_place) {
    case 0:
        bdyshow_place++;
        break;
    case 1:
        strbrinkLoop--;
        if (strbrinkLoop == 0) {
            bdyshow_place++;
        }
        break;
    case 2:
        tHotLegIcon_pos.xx -= 3;
        tHotLegIcon_pos.ww += 6;
        if (tHotLegIcon_pos.xx < -54) {
            tHotLegIcon_pos.xx = -54;
        }
        if (tHotLegIcon_pos.ww > 104) {
            tHotLegIcon_pos.ww = 104;
        }
        if (tHotLegIcon_pos.xx == -54 && tHotLegIcon_pos.ww == 104) {
            bdyshow_place++;
        }
        break;
    case 3:
        humanFade++;
        if (humanFade > 128) {
            humanFade = 128;
            tOrder.sub_mode++;
            msgCnt = 0;
            msgLoopFlag = 1;
            gldResMsg_Plage = kGldRes_BdyShow;
        }
        break;
    }
    strbrink++;
}

/*
================
gd_result_bodyShow_disp

Draws the body show on the map, as far as it has come up
================
*/
void gd_result_bodyShow_disp(void)
{
    StSprite *ptSprit;
    int tex_nb;
    int area_nb = tTitleSaveGame.select_area;
    int xx;
    int yy;

    tex_nb = (strbrink >> 4) & 1;
    switch (bdyshow_place) {
    case 3:
        xx = tStage_pos[area_nb][4].xx - tHuman_pos.ww / 2;
        yy = tStage_pos[area_nb][4].yy - tHuman_pos.hh / 4;
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tHuman.pic_group, tHuman.pic, 1);
        Sprite_setUV(ptSprit, tHuman.xx, tHuman.yy, tHuman.xx + tHuman.ww - 1, tHuman.yy + tHuman.hh - 1);
        Sprite_setRect(ptSprit, xx, yy, tHuman_pos.ww, tHuman_pos.hh);
        Sprite_setRGBA(ptSprit, humanFade, humanFade, humanFade, humanFade);
        Sprite_setZ(ptSprit, 310010);
        Sprite_entry(ptSprit);
    case 2:
        xx = tStage_pos[area_nb][4].xx - tHotLegIcon_pos.ww / 2;
        yy = tStage_pos[area_nb][4].yy - tHotLegIcon_pos.hh / 4;
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tHotLegIcon.pic_group, tHotLegIcon.pic, 1);
        Sprite_setUV(ptSprit, tHotLegIcon.xx, tHotLegIcon.yy, tHotLegIcon.xx + tHotLegIcon.ww - 1, tHotLegIcon.yy + tHotLegIcon.hh - 1);
        Sprite_setRect(ptSprit, xx, yy, tHotLegIcon_pos.ww, tHotLegIcon_pos.hh);
        Sprite_setZ(ptSprit, 310000);
        Sprite_entry(ptSprit);
    case 1:
        xx = tStage_pos[area_nb][4].xx - tHotLeg_pos.ww / 2;
        yy = tStage_pos[area_nb][4].yy - tHotLeg_pos.hh / 4;
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tHotLeg[tex_nb].pic_group, tHotLeg[tex_nb].pic, 1);
        Sprite_setUV(ptSprit, tHotLeg[tex_nb].xx, tHotLeg[tex_nb].yy, tHotLeg[tex_nb].xx + tHotLeg[tex_nb].ww - 1,
                tHotLeg[tex_nb].yy + tHotLeg[tex_nb].hh - 1);
        Sprite_setRect(ptSprit, xx, yy, tHotLeg_pos.ww, tHotLeg_pos.hh);
        Sprite_setZ(ptSprit, 310010);
        Sprite_entry(ptSprit);
        return;
    }
}

/*
================
gd_result_bdyShow_msg

The friend tells about the body show
================
*/
static void gd_result_bdyShow_msg(void)
{
    if (enter_wait(220, 95, trg1)) {
        if (msgLoopFlag) {
            msgCnt += 2;
        } else {
            msgLoopFlag = 0;
            tOrder.sub_mode = kGD_RESULT_END;
        }
    }
}

/*
================
gd_result_end

Goes to the next mode: the player's home, the body show, or the next round of an event
================
*/
static void gd_result_end(void)
{
    int winCnt = getModeIfWinCount();

    bobEventEnd_check();
    if (TableInterface_GetResultStatus() != 0) {
        cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_HOME);
        return;
    }

    switch (tTitleSaveGame.select_stage) {
    case GT_RESOURCE_SCENARIO_STAGE_EVENT:
        if (tTitleSaveGame.game_result == 0) {
            if (TableInterface_IsBobEvent()) {
                if (winCnt >= TableInterface_ScenarioEventMax(tTitleSaveGame.select_area)) {
                    cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_HOME);
                } else {
                    setFadeOutToLoading(kMD_GOLDEN_EVENT);
                }
            } else {
                if (winCnt >= TableInterface_ScenarioEventMax(tTitleSaveGame.select_area)) {
                    cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_BODYSHOW);
                } else {
                    setFadeOutToLoading(kMD_GOLDEN_EVENT);
                }
            }
        } else {
            cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_HOME);
        }
        break;
    case GT_RESOURCE_SCENARIO_STAGE_STREET:
    case GT_RESOURCE_SCENARIO_STAGE_HOP:
    case GT_RESOURCE_SCENARIO_STAGE_DANCE:
        cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_HOME);
        break;
    }
}

/*
================
Md_gd_result

The story's results, from the first frame to the last
================
*/
void Md_gd_result(void)
{
    int mode = tOrder.main_mode;

    SubModeWorkInit();
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    Framework_setup(&pDefaultGC->fw);
    Framework_setBGCOL(&pDefaultGC->fw, 0, 0, 0);
    GoldenGameEndToUnNnecessitySG();
    gd_result_init();
    goldenResult_decision();
    sceGsSyncV(0);

    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        CmnSprt_frame_init();
        (*gd_result_jump[tOrder.sub_mode])();
        gd_result_disp();
        Event();
        GC_frameEnd(pDefaultGC);
    }
    gd_result_exit();
    PauseSndBGM();
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
    if (nextStage == 1) {
        setGoldenNextGameData();
    }
    CloseAllSnd();
}

/*
================
getGameResult

Who has won: 0 the player, 1 the other one, 2 nobody. On the street the player wins when everybody is his fan, and training is always won.
================
*/
int getGameResult(int area_nb, int stage_nb, int result_1p, int result_2p)
{
    int gameResult = 0;

    winMsgNb = rand() % 5;
    switch (stage_nb) {
    case GT_RESOURCE_SCENARIO_STAGE_STREET:
        if (GetTotalGalleryOfArea(area_nb) == GetTotalFansOfArea(area_nb)) {
            gameResult = 0;
        } else {
            gameResult = 1;
        }
        if (area_nb == GT_RESOUTCE_AREA_TRANING) {
            winMsgNb = 5;
            gameResult = 0;
        }
        break;
    case GT_RESOURCE_SCENARIO_STAGE_HOP:
        if (result_1p > result_2p) {
            gameResult = 0;
        } else if (result_1p < result_2p) {
            gameResult = 1;
        } else {
            gameResult = 2;
        }
        if (tTitleSaveGame.select_area == GT_RESOUTCE_AREA_TRANING) {
            winMsgNb = 5;
            gameResult = 0;
        }
        break;
    case GT_RESOURCE_SCENARIO_STAGE_DANCE:
        if (result_1p > result_2p) {
            gameResult = 0;
        } else if (result_1P < result_2P) {
            gameResult = 1;
        } else {
            gameResult = 2;
        }
        break;
    case GT_RESOURCE_SCENARIO_STAGE_EVENT:
        if (result_1p > result_2p) {
            gameResult = 0;
        } else if (result_1p < result_2p) {
            gameResult = 1;
        } else {
            gameResult = 2;
        }
        break;
    }
    return gameResult;
}

/*
================
setStageClearFlag

Counts the stages that were played, won and lost, and notes which ones are done
================
*/
void setStageClearFlag(int area_nb, int stage_nb, int game_result)
{
    if (TableInterface_GetResultStatus() == 0) {
        switch (stage_nb) {
        case GT_RESOURCE_SCENARIO_STAGE_STREET:
            tTitleSaveGame.stagemap_status[area_nb].street_cnt++;
            if (GetTotalGalleryOfArea(area_nb) == GetTotalFansOfArea(area_nb)) {
                tTitleSaveGame.stagemap_status[area_nb].street_clear = 1;
                tTitleSaveGame.stagemap_status[area_nb].street_win_cnt++;
            } else {
                tTitleSaveGame.stagemap_status[area_nb].street_lost_cnt++;
            }
            if (area_nb == GT_RESOUTCE_AREA_TRANING) {
                tTitleSaveGame.stagemap_status[area_nb].street_clear = 1;
                tTitleSaveGame.stagemap_status[area_nb].street_win_cnt++;
            }
            break;
        case GT_RESOURCE_SCENARIO_STAGE_HOP:
            tTitleSaveGame.stagemap_status[area_nb].hop_cnt++;
            if (game_result == 0) {
                tTitleSaveGame.stagemap_status[area_nb].hop_win_cnt++;
                tTitleSaveGame.stagemap_status[area_nb].hop_clear = 1;
            } else {
                tTitleSaveGame.stagemap_status[area_nb].hop_lost_cnt++;
            }
            if (area_nb == GT_RESOUTCE_AREA_TRANING) {
                tTitleSaveGame.stagemap_status[area_nb].hop_win_cnt++;
                tTitleSaveGame.stagemap_status[area_nb].hop_clear = 1;
            }
            break;
        case GT_RESOURCE_SCENARIO_STAGE_DANCE:
            if (game_result == 0) {
                tTitleSaveGame.stagemap_status[area_nb].dance_clear = 1;
                tTitleSaveGame.stagemap_status[area_nb].dance_win_cnt++;
            } else {
                tTitleSaveGame.stagemap_status[area_nb].dance_lost_cnt++;
            }
            tTitleSaveGame.stagemap_status[area_nb].dance_cnt++;
            break;
        case GT_RESOURCE_SCENARIO_STAGE_EVENT:
            if (TableInterface_IsBobEvent() == 0) {
                if (game_result == 0) {
                    if (getModeIfWinCount() >= TableInterface_ScenarioEventMax(tTitleSaveGame.select_area)) {
                        tTitleSaveGame.stagemap_status[area_nb].event_clear = 1;
                        tTitleSaveGame.stagemap_status[area_nb].event_cnt++;
                        tTitleSaveGame.stagemap_status[area_nb].event_win_cnt++;
                    }
                } else {
                    tTitleSaveGame.stagemap_status[area_nb].event_lost_cnt++;
                }
            }
            break;
        }
    }
}

/*
================
setAreaClearFlag

Notes that an area is done, and the whole story with the last event
================
*/
void setAreaClearFlag(void)
{
    if (tTitleSaveGame.select_area == GT_RESOUTCE_AREA_TRANING) {
        if (tTitleSaveGame.stagemap_status[GT_RESOUTCE_AREA_TRANING].street_clear == 1
                && tTitleSaveGame.stagemap_status[GT_RESOUTCE_AREA_TRANING].hop_clear == 1) {
            tTitleSaveGame.stagemap_status[GT_RESOUTCE_AREA_TRANING].all_clear = 1;
        }
    } else {
        if (tTitleSaveGame.stagemap_status[tTitleSaveGame.select_area].event_clear == 1) {
            tTitleSaveGame.stagemap_status[tTitleSaveGame.select_area].all_clear = 1;
        }
        if (TableInterface_IsBobEvent() == 0) {
            if (tTitleSaveGame.select_area == GT_RESOURCE_AREA_RADICAL && isStageClear) {
                if (tTitleSaveGame.select_stage == GT_RESOURCE_SCENARIO_STAGE_EVENT) {
                    tTitleSaveGame.golden_clear = 1;
                    gIsGoldenGamClear = 1;
                } else {
                    gIsGoldenGamClear = 0;
                }
            }
        }
    }
}

/*
================
bobEventEnd_check

Ends the friend's event of an area
================
*/
void bobEventEnd_check(void)
{
    if (TableInterface_GetResultStatus() != 0 && tTitleSaveGame.bobEvent[tTitleSaveGame.select_area] == 1) {
        tTitleSaveGame.bobEvent[tTitleSaveGame.select_area] = 2;
    }

    switch (tTitleSaveGame.select_area) {
    case GT_RESOUTCE_AREA_TRANING:
    case GT_RESOURCE_AREA_BEGINER:
    case GT_RESOURCE_AREA_MINOR:
    case GT_RESOURCE_AREA_MAJOR:
    case GT_RESOURCE_AREA_SLUM:
        if (tTitleSaveGame.bobEvent[tTitleSaveGame.select_area] == 1) {
            tTitleSaveGame.bobEvent[tTitleSaveGame.select_area] = 2;
        }
        break;
    case GT_RESOURCE_AREA_RADICAL:
        if (tTitleSaveGame.bobEvent[tTitleSaveGame.select_area] == 1) {
            if (tTitleSaveGame.game_result == 1 || tTitleSaveGame.game_result == 2) {
                tTitleSaveGame.bobEvent[tTitleSaveGame.select_area] = 2;
            } else if (tTitleSaveGame.game_result == 0 && nextStage == 0) {
                tTitleSaveGame.bobEvent[tTitleSaveGame.select_area] = 2;
            }
        }
        break;
    }
}

/*
================
momentClearStageMapStatus

Takes the mark off a stage that is won once more, so that its cup can fly in again
================
*/
void momentClearStageMapStatus(int area, int stage, int isClear)
{
    if (isClear) {
        switch (stage) {
        case GT_RESOURCE_SCENARIO_STAGE_STREET:
            tTitleSaveGame.stagemap_status[area].street_clear = 0;
            return;
        case GT_RESOURCE_SCENARIO_STAGE_HOP:
            tTitleSaveGame.stagemap_status[area].hop_clear = 0;
            return;
        case GT_RESOURCE_SCENARIO_STAGE_DANCE:
            tTitleSaveGame.stagemap_status[area].dance_clear = 0;
            return;
        case GT_RESOURCE_SCENARIO_STAGE_EVENT:
            tTitleSaveGame.stagemap_status[area].event_clear = 0;
            return;
        }
    }
}

/*
================
bodyshowIconClose

Leaves the body show out of the map
================
*/
void bodyshowIconClose(void)
{
    if (max_stage_num == 5) {
        max_stage_num = 4;
    }
}

/*
================
debug_result

For tests: L1 or L2 decides who wins. Nothing calls it.
================
*/
void debug_result(void)
{
    printf("debug res\n");
    if (pad1 & SCE_PADL1) {
        TableInterface_SetResultStatus(0);
        TableInterface_SetPoint(0, 400);
        TableInterface_SetPoint(1, 0);
    } else if (pad1 & SCE_PADL2) {
        TableInterface_SetResultStatus(0);
        TableInterface_SetPoint(0, 0);
        TableInterface_SetPoint(1, 400);
    }
}
