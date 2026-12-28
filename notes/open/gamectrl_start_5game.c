// gamectrl_start_5game (prog/5game/5game.c, 440 bytes): 0 of 110 instructions differ, with a guess in the place of a statement that the compiler dropped
//
// OPEN: what is divided by 60 is a guess. In front of PF_Msg() on line 410 the original loads 60 and tests it for 0 as in front of a division, and
// nothing uses the result, so the compiler dropped the division and what was divided. The records have a mark for a local of the function that got
// no register. Without the statement 6 of 110 instructions differ. gamectrl_play_5game() works out the seconds that are left in the same way and
// doesn't use them on line 1209, but there the address of the round's time shows what it was.
/*
================
gamectrl_start_5game

The start: puts the cars in their places and shows "ready" for two seconds and "go" for one.
================
*/
static void gamectrl_start_5game(void)
{
    int rate;    // our name

    if (tSubWork.timer[0] == 0) {
        pDefaultGC->camera.viewangle = 0.81f;
        PlayGameStreamAuto();
        BedDance_Transform_PointInit();
        EfxStage_ReqAnim(&tEfx, 1, 0, 30);
        DanceCarPosSetting(0, -250.0f, 100.0f, 165.0f);
        if (BedDance_RegistPlayerNum() >= 2) {
            DanceCarPosSetting(1, 250.0f, 100.0f, -165.0f);
        }
    }
    if (tSubWork.timer[0] < 120) {
        rate = tSubWork.timer[0] / 60;    // guess: what is divided by 60; nothing reads it
        PF_Msg(0, -10, 0, 1.0f, 62);
        if (tSubWork.timer[0] == 10) {
            MC_req(0x83F06);
        }
    } else {
        PF_Msg(0, -10, 11, 1.0f, 62);
        if (tSubWork.timer[0] == 120) {
            MC_req(0x83F07);
        }
    }
    if (tSubWork.timer[0] > 180) {
        tSubWork.timer[0] = 0;
        tOrder.sub_mode++;
        pDefaultGC->camera.viewangle = 1.1f;
    }
    BedDance_GameState_ExCarRoutine(0);
    if (BedDance_RegistPlayerNum() >= 2) {
        BedDance_GameState_ExCarRoutine(1);
    }
    tSubWork.timer[0]++;
}
