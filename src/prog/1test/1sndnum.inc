// 1sndnum.inc -- which music a game plays. 1sndsub.c includes it. The numbers are sound codes for PlayGameStream()

/*
================
GetArcadeHopStreamNum

The music for the next game of hopping in the arcade mode: another one each time
================
*/
static int GetArcadeHopStreamNum(void)
{
    static short TBL[6] = { 0x3F00, 0x3F02, 0x3F05, 0x3F0D, 0x3F07, 0x3F02 };
    int nn = TableInterface_ArcadeMode()->playCount % (sizeof(TBL) / sizeof(TBL[0]));    // our name

    printf("PLAY COUNT[HOP]=%d\n", nn);
    return TBL[nn];
}

/*
================
GetArcadeDanceStreamNum

The music for the next game of dancing in the arcade mode: another one each time
================
*/
static int GetArcadeDanceStreamNum(void)
{
    static short TBL[6] = { 0x3F01, 0x3F00, 0x3F06, 0x3F10, 0x3F01, 0x3F08 };
    int nn = TableInterface_ArcadeMode()->playCount % (sizeof(TBL) / sizeof(TBL[0]));    // our name

    printf("PLAY COUNT[DANCE]=%d\n", nn);
    return TBL[nn];
}

/*
================
GetArcadeRadicalStreamNum

The music for the next game of radical hopping in the arcade mode: another one each time
================
*/
static int GetArcadeRadicalStreamNum(void)
{
    static short TBL[6] = { 0x3F00, 0x3F02, 0x3F11, 0x3F0D, 0x3F09, 0x3F07 };
    int nn = TableInterface_ArcadeMode()->playCount % (sizeof(TBL) / sizeof(TBL[0]));    // our name

    printf("PLAY COUNT[RADICAL]=%d\n", nn);
    return TBL[nn];
}

/*
================
GetArcadeUnlimitedStreamNum

The music for the next game of the unlimited class in the arcade mode: another one each time
================
*/
static int GetArcadeUnlimitedStreamNum(void)
{
    static short TBL[6] = { 0x3F00, 0x3F02, 0x3F11, 0x3F0D, 0x3F09, 0x3F07 };
    int nn = TableInterface_ArcadeMode()->playCount % (sizeof(TBL) / sizeof(TBL[0]));    // our name

    printf("PLAY COUNT[UNLIM]=%d\n", nn);
    return TBL[nn];
}

/*
================
GetArcadeStreamNum
================
*/
static int GetArcadeStreamNum(void)
{
    StMODEIF_ARCADE *mode = TableInterface_ArcadeMode();    // our name

    switch (mode->mode) {
    case 0:
        return GetArcadeHopStreamNum();
    case 1:
        return GetArcadeDanceStreamNum();
    case 2:
        return GetArcadeRadicalStreamNum();
    default:
        _ASSERT("1test/1sndnum.inc", 106);
    case 3:
        return GetArcadeUnlimitedStreamNum();
    }
}

/*
================
GetScenarioStreetStreamNum

The music for a street battle in the scenario mode, by the area
================
*/
static int GetScenarioStreetStreamNum(void)
{
    static short TBL[6] = { 0x3F0E, 0x3F04, 0x3F0A, 0x3F0B, 0x3F03, 0x3F0F };
    int nn = TableInterface_CurrentArea() % (sizeof(TBL) / sizeof(TBL[0]));    // our name

    printf("PLAY AREA[STREET]=%d\n", nn);
    return TBL[nn];
}

/*
================
GetScenarioHopStreamNum

The music for hopping in the scenario mode, by the area
================
*/
static int GetScenarioHopStreamNum(void)
{
    static short TBL[6] = { 0x3F00, 0x3F02, 0x3F05, 0x3F0D, 0x3F07, 0x3F02 };
    int nn = TableInterface_CurrentArea() % (sizeof(TBL) / sizeof(TBL[0]));    // our name

    printf("PLAY AREA[HOP]=%d\n", nn);
    return TBL[nn];
}

/*
================
GetScenarioDanceStreamNum

The music for dancing in the scenario mode, by the area
================
*/
static int GetScenarioDanceStreamNum(void)
{
    static short TBL[6] = { 0x3F00, 0x3F00, 0x3F06, 0x3F10, 0x3F01, 0x3F08 };
    int nn = TableInterface_CurrentArea() % (sizeof(TBL) / sizeof(TBL[0]));    // our name

    printf("PLAY AREA[DANCE]=%d\n", nn);
    return TBL[nn];
}

/*
================
GetScenarioEventStreamNum

The music for an event in the scenario mode, by the area, and another one each time
================
*/
static int GetScenarioEventStreamNum(void)
{
    static short TRAINING[] = { 0x3F00 };
    static short BIGINER[] = { 0x3F00, 0x3F02, 0x3F00, 0x3F00, 0x3F00 };
    static short MINER[] = { 0x3F11, 0x3F02, 0x3F00, 0x3F00, 0x3F00 };
    static short MEJOR[] = { 0x3F0D, 0x3F02, 0x3F00, 0x3F00, 0x3F00 };
    static short SLAM[] = { 0x3F09, 0x3F01, 0x3F02, 0x3F00, 0x3F00 };
    static short RADICUL[] = { 0x3F0D, 0x3F07, 0x3F00, 0x3F02, 0x3F00 };
    static short *TBL[] = { TRAINING, BIGINER, MINER, MEJOR, SLAM, RADICUL };
    StMODEIF_SCENARIO *ss = TableInterface_ScenarioMode();
    int nn = TableInterface_CurrentArea() % (sizeof(TBL) / sizeof(TBL[0]));    // our name
    int cc = ss->playCount % (sizeof(BIGINER) / sizeof(BIGINER[0]));           // our name
    short *tbl = TBL[nn];

    printf("PLAY COUNT[EVENT]=%d\n", nn);
    return tbl[cc];    // BUG: TRAINING has only one, so cc is too great for it when the area is 0
}

/*
================
GetScenarioStreamNum
================
*/
static int GetScenarioStreamNum(void)
{
    StMODEIF_SCENARIO *mode = TableInterface_ScenarioMode();    // our name

    switch (mode->mode) {
    case 0:
        return GetScenarioStreetStreamNum();
    case 1:
        return GetScenarioHopStreamNum();
    case 2:
        return GetScenarioDanceStreamNum();
    default:
        _ASSERT("1test/1sndnum.inc", 264);
    case 3:
        return GetScenarioEventStreamNum();
    }
}

/*
================
GetGameStreamNum

The music for the game that begins now
================
*/
static int GetGameStreamNum(void)
{
    if (TableInterface_IsGameMode() == 1) {
        return GetArcadeStreamNum();
    }
    return GetScenarioStreamNum();
}

/*
================
PlayGameStreamAuto

Plays the music that belongs to the mode, the game and the area
================
*/
void PlayGameStreamAuto(void)
{
    printf("Auto Stream\n");
    PlayGameStream(GetGameStreamNum());
}
