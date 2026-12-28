// 5sndtbl.c -- which of the announcer's sentences belongs to what

#include "common.h"

static int conditions_mc_table[] = { 409352, 409344, 409345, 409346, 409347, 409348, 409349 };

/*
================
GameMCSound_Condition

Lets the announcer say how a player is doing (`condition`)
================
*/
void GameMCSound_Condition(int condition)
{
    MC_req(conditions_mc_table[condition]);
}

static int dancemenu_mc_table[] = {
    409352, 343808, 343809, 343812, 343813, 343814, 343814, 343811, 343816, 343817, 343810, 409349, 343819, 343820,
    343824, 343824, 343825, 343818, 343815, 343821, 343823, 343822, 409348, 409348, 409348, 343825, 343826, 409349,
    409347, 409348, 409344, 409349, 474885, 474885
};

/*
================
GameMCSound_DanceMenu

Lets the announcer say which dance step is asked for
================
*/
void GameMCSound_DanceMenu(int danceMenuID)
{
    MC_req(dancemenu_mc_table[danceMenuID]);
}
