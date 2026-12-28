// gamectrl_intro_5game (prog/5game/5game.c, 524 bytes): 0 of 131 instructions differ, with a guess in the place of a statement that the compiler dropped
//
// OPEN: what is divided by 120 is a guess. Line 304 loads 120 and tests it for 0 as in front of a division (2665C8 to 2665D0), and nothing uses the
// result, so the compiler dropped the division and what was divided. Without the statement 7 of 131 instructions differ.
/*
================
gamectrl_intro_5game

The entrance: the cars drive in by themselves, with fireworks and voices from the audience. It ends with the stage's animation, or when a player presses start or circle.
================
*/
static void gamectrl_intro_5game(void)
{
    StMKF *pMkf;

    if ((trg1 & (SCE_PADstart | SCE_PADRright)) || (trg2 & (SCE_PADstart | SCE_PADRright))) {
        tOrder.sub_mode++;
        EfxAnim_killEv(tEfx.sg_bg, 0);
        return;
    }
    ReqDragon_Intro();
    tSubWork.val[0] = 1;
    EfxStage_LauchStageEffect(&tEfx);
    pMkf = EfxAnim_getMKF(tEfx.sg_bg, 0);
    if (pMkf) {
        if (pMkf->frame > pMkf->end_frame - 120) {
            int rate;    // our name

            rate = (pMkf->end_frame - pMkf->frame) / 120;    // guess: what is divided by 120; nothing reads it
        } else {
            intro_randam_effect();
        }
        if (pMkf->frame == 300) {
            PlaySndVOICE(0x23F00);
            if (RndGen() & 2) {
                RequestSndKansei(voice_kansei_tbl[RndGen() % 3]);
            }
        }
        if (pMkf->frame == 600) {
            MC_req(0x43F00);
        }
    }
    BedDance_GameState_AutoPilot(0);
    if (BedDance_RegistPlayerNum() >= 2) {
        BedDance_GameState_AutoPilot(1);
    }
    tSubWork.val[1] = 0;
    if (tSubWork.ff[0] > 0.0f) {
        tSubWork.ff[0] -= 0.05f;
    }
    BedDance_GameState_ExCarRoutine(0);
    if (BedDance_RegistPlayerNum() >= 2) {
        BedDance_GameState_ExCarRoutine(1);
    }
    if (!EfxAnim_isPlay(tEfx.sg_bg, 0)) {
        tOrder.sub_mode++;
    }
}
