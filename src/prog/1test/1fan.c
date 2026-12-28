// 1fan.c -- the fans that the player has won, area by area. Every person at the street stands for ten: the functions with Real count the persons, the
// others give ten times as many, except in the training (area 0).

#include "common.h"

static int RealGetTotalGalleryOfArea(int AreaNum);
static int RealGetTotalFansOfArea(int AreaNum);
static int RealGetNewFansOfArea(int AreaNum);
static void ResetAreaFanBuff(StAREAFAN *FAN, int AreaNum);
static int RealGetTotalGalleryOfBackArea(int NowArea);
static int RealGetTotalFansOfBackArea(int NowArea);
static int RealGetClearFansOfBackArea(int NowArea);
static int RealGet1stClearFansOfBackArea(int NowArea);
static StAREAFAN fan[6];

/*
================
printAreaGallery

Writes for the developer how many people the areas have
================
*/
void printAreaGallery(void)
{
    printf("AREA1=%d\n", fan[1].TotalGallery);
    printf("AREA2=%d\n", fan[2].TotalGallery);
    printf("AREA3=%d\n", fan[3].TotalGallery);
    printf("AREA4=%d\n", fan[4].TotalGallery);
    printf("AREA5=%d\n", fan[5].TotalGallery);
}

/*
================
RealGetTotalGalleryOfArea

Returns how many people an area has
================
*/
static int RealGetTotalGalleryOfArea(int AreaNum)
{
    return fan[AreaNum].TotalGallery;
}

/*
================
GetTotalGalleryOfArea

The same times ten
================
*/
int GetTotalGalleryOfArea(int AreaNum)
{
    if (AreaNum > 0) {
        return RealGetTotalGalleryOfArea(AreaNum) * 10;
    }
    return RealGetTotalGalleryOfArea(AreaNum);
}

/*
================
RealGetTotalFansOfArea

Returns how many of them are fans
================
*/
static int RealGetTotalFansOfArea(int AreaNum)
{
    return fan[AreaNum].TotalFans;
}

/*
================
GetTotalFansOfArea

The same times ten
================
*/
int GetTotalFansOfArea(int AreaNum)
{
    if (AreaNum > 0) {
        return RealGetTotalFansOfArea(AreaNum) * 10;
    }
    return RealGetTotalFansOfArea(AreaNum);
}

/*
================
RealGetNewFansOfArea

Returns how many have become fans in the last battle
================
*/
static int RealGetNewFansOfArea(int AreaNum)
{
    return fan[AreaNum].NewFans;
}

/*
================
GetNewFansOfArea

The same times ten
================
*/
int GetNewFansOfArea(int AreaNum)
{
    if (AreaNum > 0) {
        return RealGetNewFansOfArea(AreaNum) * 10;
    }
    return RealGetNewFansOfArea(AreaNum);
}

/*
================
GetFanRateOfArea

Returns how many of an area's people are fans, 0.0 to 1.0. Nothing in the game calls it.
================
*/
float GetFanRateOfArea(int AreaNum)
{
    int gg;
    int ff;

    gg = RealGetTotalGalleryOfArea(AreaNum);
    ff = RealGetTotalFansOfArea(AreaNum);
    if (gg) {
        return (float) ff / (float) gg;
    }
    return 0.0f;
}

/*
================
GetFanWork

Returns the fans of an area
================
*/
StAREAFAN *GetFanWork(int AreaNum)
{
    return &fan[AreaNum];
}

/*
================
ResetAreaFanBuff

Makes an area begin without fans
================
*/
static void ResetAreaFanBuff(StAREAFAN *FAN, int AreaNum)
{
    int ii;

    FAN->TotalGallery = GetNobjOfAreaNum(AreaNum);
    FAN->TotalFans = 0;
    FAN->NewFans = 0;
    for (ii = 0; ii < 320; ii++) {
        FAN->FAN[ii].Flag = 0;
        FAN->FAN[ii].Score = 0;
    }
}

/*
================
ResetAllAreaFanBuffer

The same for all areas, in a copy
================
*/
void ResetAllAreaFanBuffer(StAREAFAN *Buffer)
{
    int ii;

    for (ii = 0; ii < 6; ii++) {
        ResetAreaFanBuff(&Buffer[ii], ii);
    }
}

/*
================
ResetAllAreaFan

The same for all areas
================
*/
void ResetAllAreaFan(void)
{
    ResetAllAreaFanBuffer(fan);
    printAreaGallery();
}

/*
================
ResetAreaFanOfAreaNum

The same for one area
================
*/
void ResetAreaFanOfAreaNum(int AreaNum)
{
    ResetAreaFanBuff(GetFanWork(AreaNum), AreaNum);
}

/*
================
CopyFanDataToBuffer

Copies all areas out, to save them
================
*/
void CopyFanDataToBuffer(void *Buffer)
{
    memcpy(Buffer, fan, sizeof(fan));
}

/*
================
CopyBufferToFanData

Copies all areas back
================
*/
void CopyBufferToFanData(void *Buffer)
{
    memcpy(fan, Buffer, sizeof(fan));
}

/*
================
RealGetTotalFansOfAllArea

Returns how many fans a copy has in all areas
================
*/
int RealGetTotalFansOfAllArea(void *Buff)
{
    StAREAFAN *fan;
    int ttl;
    int ii;

    fan = Buff;
    ttl = 0;
    for (ii = 1; ii < 6; ii++) {
        ttl += fan[ii].TotalFans;
    }
    return ttl;
}

/*
================
GetTotalFansOfAllArea

The same times ten
================
*/
int GetTotalFansOfAllArea(void *Buff)
{
    return RealGetTotalFansOfAllArea(Buff) * 10;
}

/*
================
RealGetTotalGalleryOfBackArea

Returns how many people the areas up to this one have together
================
*/
static int RealGetTotalGalleryOfBackArea(int NowArea)
{
    int ttl;
    int ii;

    ttl = 0;
    for (ii = 1; ii <= NowArea; ii++) {
        ttl += RealGetTotalGalleryOfArea(ii);
    }
    return ttl;
}

/*
================
GetTotalGalleryOfBackArea

The same times ten
================
*/
int GetTotalGalleryOfBackArea(int NowArea)
{
    return RealGetTotalGalleryOfBackArea(NowArea) * 10;
}

/*
================
RealGetTotalFansOfBackArea

Returns how many fans the areas up to this one have together
================
*/
static int RealGetTotalFansOfBackArea(int NowArea)
{
    int ttl;
    int ii;

    ttl = 0;
    for (ii = 1; ii <= NowArea; ii++) {
        ttl += RealGetTotalFansOfArea(ii);
    }
    return ttl;
}

/*
================
GetTotalFansOfBackArea

The same times ten
================
*/
int GetTotalFansOfBackArea(int NowArea)
{
    return RealGetTotalFansOfBackArea(NowArea) * 10;
}

/*
================
GetFansRateOfBackArea

Returns how many of the people up to this area are fans, 0.0 to 1.0. Nothing in the game calls it.
================
*/
float GetFansRateOfBackArea(int NowArea)
{
    int ff;
    int gg;

    ff = GetTotalFansOfBackArea(NowArea);
    gg = GetTotalGalleryOfBackArea(NowArea);
    printf("FUN RATE[%d][%d/%d]\n", NowArea, ff, gg);
    if (gg) {
        return (float) ff / (float) gg;
    }
    return 0.0f;
}

/*
================
RealGetClearFansOfBackArea

Returns how many fans the player needs up to this area for the next one to open
================
*/
static int RealGetClearFansOfBackArea(int NowArea)
{
    static float TBL[6] = { 0.0f, 70.0f, 213.0f, 365.0f, 532.0f, 800.0f };
    return (int) TBL[(unsigned int) NowArea < 6 ? NowArea : 5];
}

/*
================
GetClearFansOfBackArea

The same times ten
================
*/
int GetClearFansOfBackArea(int NowArea)
{
    return RealGetClearFansOfBackArea(NowArea) * 10;
}

/*
================
GetClearFansRateOfBackArea

The same as a part of all people, 0.0 to 1.0. Nothing in the game calls it.
================
*/
float GetClearFansRateOfBackArea(int NowArea)
{
    float cc;
    float dd;

    cc = GetClearFansOfBackArea(NowArea);
    dd = GetTotalGalleryOfBackArea(NowArea);
    return cc / dd;
}

/*
================
RealGet1stClearFansOfBackArea

Returns how many fans the player needs for the event in the middle of areas 3 and 4
================
*/
static int RealGet1stClearFansOfBackArea(int NowArea)
{
    static float TBL[6] = { 1.0f, 1.0f, 1.0f, 350.0f, 490.0f, 1.0f };
    return (int) TBL[(unsigned int) NowArea < 6 ? NowArea : 5];
}

/*
================
Get1stClearFansOfBackArea

The same times ten
================
*/
int Get1stClearFansOfBackArea(int NowArea)
{
    return RealGet1stClearFansOfBackArea(NowArea) * 10;
}

/*
================
Get1stClearFansRateOfBackArea

The same as a part of all people, 0.0 to 1.0. Nothing in the game calls it.
================
*/
float Get1stClearFansRateOfBackArea(int NowArea)
{
    float cc;
    float dd;

    cc = Get1stClearFansOfBackArea(NowArea);
    dd = GetTotalGalleryOfBackArea(NowArea);
    return cc / dd;
}

/*
================
IsAreaClearOnStreet

Returns -1 when the player has enough fans up to this area, 0 when not
================
*/
int IsAreaClearOnStreet(int Area)
{
    int now;
    int lim;
    int nn;

    now = GetTotalFansOfBackArea(Area);
    lim = GetClearFansOfBackArea(Area);
    nn = GetTotalFansOfArea(Area);
    printf("HANTEI FAN[%d] %d/%d %d/%d\n", Area, now, lim, nn, GetTotalGalleryOfArea(Area));
    return now < lim ? 0 : -1;
}

/*
================
IsArea1stClearOnStreet

The same for the event in the middle of the area
================
*/
int IsArea1stClearOnStreet(int Area)
{
    if (GetTotalFansOfBackArea(Area) >= Get1stClearFansOfBackArea(Area)) {
        return -1;
    }
    return 0;
}
