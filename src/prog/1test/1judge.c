// 1judge.c -- the judge of the street battles: which trick the car has just done, and how many points somebody at the edge of the street gives for it

#include "common.h"

static int GetWazaScore(void);
static int GetWazaNumber(void *Car);
static void MakeRacialPointRate(void);
static StWAZATBL WAZA[] = {
    { 0, 0, NULL },
    { 3000, 0x10, "Front-hop" },
    { 3000, 0x30, "Double Front-hop" },
    { 3000, 0x70, "Triple Front-hop" },
    { 3000, 0xF0, "Great Front-hop" },
    { 3000, 0x100, "Rear-hop" },
    { 3000, 0x300, "Double Rear-hop" },
    { 3000, 0x700, "Triple Rear-hop" },
    { 3000, 0xF00, "Great Rear-hop" },
    { 3000, 0x1, "4Wheel-hop" },
    { 3000, 0x3, "Double 4Wheel-hop" },
    { 3000, 0x7, "Triple 4Wheel-hop" },
    { 3000, 0xF, "Great 4Wheel-hop" },
    { 3000, 0x10000, "F/B-seesaw" },
    { 3000, 0x30000, "Double F/B-seesaw" },
    { 3000, 0x70000, "Triple F/B-seesaw" },
    { 3000, 0xF0000, "Great F/B-seesaw" },
    { 3000, 0x1000, "Side to Side" },
    { 3000, 0x3000, "Double Side to Side" },
    { 3000, 0x7000, "Triple Side to Side" },
    { 3000, 0xF000, "Great Side to Side" }
};
static StJUDGELIST judge;

/*
================
GetJudgeWazaText

Returns the name of the trick that the car has just done, or NULL
================
*/
char *GetJudgeWazaText(void)
{
    return WAZA[judge.WazaNum].Name;
}

/*
================
GetJudgeWazaBit

Returns the bits of that trick, see 1strtbl.c: one more bit each time that it was repeated
================
*/
int GetJudgeWazaBit(void)
{
    return WAZA[judge.WazaNum].TypeBit;
}

/*
================
GetWazaScore

Returns the points for that trick
================
*/
static int GetWazaScore(void)
{
    return WAZA[judge.WazaNum].Score;
}

/*
================
GetWazaNumber

Returns the place of the car's trick in WAZA: which kind it is, and whether it was done once, twice, three times or more often. 0 is no trick.
================
*/
static int GetWazaNumber(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;
    int waza = 0;

    switch (car->COND.TrickNum) {
    case CAR_TRICK_FLONT: {
        int nn = car->COND.CountFront - 1;

        nn = nn < 4 ? nn : 3;
        waza = nn + 1;
        break;
    }
    case CAR_TRICK_REAR: {
        int nn = car->COND.CountRear - 1;

        nn = nn < 4 ? nn : 3;
        waza = nn + 5;
        break;
    }
    case CAR_TRICK_HEIGHT: {
        int nn = car->COND.CountHeight - 1;

        if (nn >= 0) {
            nn = nn < 4 ? nn : 3;
            waza = nn + 9;
        }
        break;
    }
    case CAR_TRICK_FLONTBACK: {
        int nn = car->COND.CountFrontBack - 1;

        nn = nn < 4 ? nn : 3;
        waza = nn + 13;
        break;
    }
    case CAR_TRICK_SIDE2SIDE: {
        int nn = car->COND.CountSide2Side - 1;

        nn = nn < 4 ? nn : 3;
        waza = nn + 17;
        break;
    }
    default:
        waza = 0;
        break;
    }
    return waza;
}

/*
================
ExStreetJudge

Looks what the car is doing. The street battle calls it in every frame.
================
*/
void ExStreetJudge(void)
{
    judge.WazaNum = GetWazaNumber(judge.Car);
}

/*
================
GetJudgeWazaScore

Returns the points that somebody at the edge of the street gives for the trick: a tenth of them when it isn't the one that he wants to see, and more
or fewer depending on the parts of the car
================
*/
int GetJudgeWazaScore(void *OBJ)
{
    int bit;
    float rate;
    float score;

    bit = GetJudgeWazaBit();
    rate = judge.PointRate[((StSTROBJ *) OBJ)->JudgeKindNum];
    score = GetWazaScore();
    if (!(bit & ((StSTROBJ *) OBJ)->JudgeBit)) {
        score = score * 0.1;
    }
    return score * rate;
}

/*
================
MakeRacialPointRate

Works out how much each of the eight kinds of people likes the car: 0.39 without any parts, 1.0 at the most
================
*/
static void MakeRacialPointRate(void)
{
    int ii;

    printf("POINT=");
    for (ii = 0; ii < 8; ii++) {
        int nn;    // our name

        nn = GetRacialPoint(ii);
        if (nn > 110.0) {
            nn = 110;
        }
        printf("%d,", nn);
        judge.PointRate[ii] = (nn + 70.0) / 180.0;
    }
    printf("\n");
}

/*
================
InitStreetJudge

Begins to judge a car
================
*/
void InitStreetJudge(void *Car)
{
    judge.Car = Car;
    MakeRacialPointRate();
    printf("RAD=%f,%f,%f,%f,%f\n", judge.PointRate[0], judge.PointRate[1], judge.PointRate[2], judge.PointRate[3], judge.PointRate[4]);
}
