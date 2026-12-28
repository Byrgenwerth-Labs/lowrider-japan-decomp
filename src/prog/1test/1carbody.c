// 1carbody.c -- the body of a car: its mass, turning and movement
//
// Every cycle the forces on the car (Car->IMPACT) become a change of its speed and of its turning, and these move and turn it.

#include "common.h"

static void CalculateCarNormals(StCAROBJ *Car);
static void PlusAeroForce2Vector(StCAROBJ *Car);
static void PlusGravity2Vector(StCAROBJ *Car);
static void PlusWorldPower2Vector(StCAROBJ *Car);
static void GetWorldMoment(StCAROBJ *Car);
static void PlusKakusokudo2Shisei(StCAROBJ *Car);
static void CalculateKakukasokudo(StCAROBJ *Car);
static void PlusKakukasokudo2Kakusokudo(StCAROBJ *Car);
static void PlusVector2BodyPosition(StCAROBJ *Car);
static void GetSquareGroundPosition(sceVu0FVECTOR *Ground, float *BasePos, sceVu0FVECTOR *Offset, float *Sisei);
static void GetBasePosition(float *Pos, sceVu0FVECTOR *Ground, sceVu0FVECTOR *Offset, float *Sisei);
static void GetMountPosition(sceVu0FVECTOR *Mount, sceVu0FVECTOR *Ground, sceVu0FVECTOR *Offset, float *Sisei);
static void SquarePosition2AverageNormal(float *Normal, sceVu0FVECTOR *Edge);

/*
================
EntryBodyCycleImpact

Enters a force on the car for this cycle. Point is a place in the world, Type says what the force does (1carimp.c).
================
*/
void EntryBodyCycleImpact(void *Car, float *Point, float *Power, int Type)
{
    sceVu0FVECTOR off;

    sceVu0SubVector(off, Point, ((StCAROBJ *) Car)->POS.GravityPosition);
    EntryCycleImpact(&((StCAROBJ *) Car)->IMPACT, Type, off, Power);
}

/*
================
CalculatBodySpeed

How fast the place Inp of the car moves in the world, in metres a second, with the turning of the car
================
*/
void CalculatBodySpeed(float *Out, float *Inp, void *Car)
{
    sceVu0FVECTOR off;
    sceVu0FVECTOR vec;

    sceVu0SubVector(off, Inp, ((StCAROBJ *) Car)->POS.GravityPosition);
    sceVu0OuterProduct(vec, ((StCAROBJ *) Car)->BODY.KakusokudoRpS, off);
    sceVu0AddVector(Out, ((StCAROBJ *) Car)->BODY.VectorMpS, vec);
}

/*
================
CalculateCarNormals

The directions of the car's axes and of its diagonals (Taikaku) in the world
================
*/
static void CalculateCarNormals(StCAROBJ *Car)
{
    static sceVu0FVECTOR RTAIKAKU = { 0.7071068f, 0.0f, 0.7071068f };
    static sceVu0FVECTOR LTAIKAKU = { -0.7071068f, 0.0f, 0.7071068f };

    sceVu0ApplyMatrix(Car->BODY.NormalX, Car->BODY.Matrix, VECTOR_X_NOR);
    sceVu0ApplyMatrix(Car->BODY.NormalY, Car->BODY.Matrix, VECTOR_Y_NOR);
    sceVu0ApplyMatrix(Car->BODY.NormalZ, Car->BODY.Matrix, VECTOR_Z_NOR);
    sceVu0ApplyMatrix(Car->BODY.NormalTaikaku[0], Car->BODY.Matrix, RTAIKAKU);
    sceVu0ApplyMatrix(Car->BODY.NormalTaikaku[1], Car->BODY.Matrix, LTAIKAKU);
}

/*
================
SetupShiseiParameter

Works out all that depends on how the car is turned. To be called whenever BODY.Quaternion has changed.
================
*/
void SetupShiseiParameter(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    Quaternion2Matrix(car->BODY.Matrix, car->BODY.Quaternion);
    InversQuaternion(car->BODY.IQuaternion, car->BODY.Quaternion);
    sceVu0InversMatrix(car->BODY.IMatrix, car->BODY.Matrix);
    CalculateCarTensor(Car);
    CalculateCarNormals(Car);
}

/*
================
GetWorldPower

Adds up the forces of this cycle. With flag 0x20 there are none.
================
*/
void GetWorldPower(StCAROBJ *Car)
{
    if (Car->Flag & 0x20) {
        sceVu0CopyVector(Car->BODY.WorldPowerKGF, VECTOR_ZERO);
    } else {
        TotalImpact2TotalPower(Car->BODY.WorldPowerKGF, &Car->IMPACT);
    }
}

/*
================
PlusAeroForce2Vector

Empty: there is no resistance of the air
================
*/
static void PlusAeroForce2Vector(StCAROBJ *Car)
{
}

/*
================
PlusGravity2Vector

Gravity, 1.3 times that of the earth. The y axis points down.
================
*/
static void PlusGravity2Vector(StCAROBJ *Car)
{
    Car->BODY.VectorMpS[1] += Car->Cycle2Sec * (9.80665 * 1.3);
}

/*
================
PlusWorldPower2Vector

Changes the speed by the forces of this cycle
================
*/
static void PlusWorldPower2Vector(StCAROBJ *Car)
{
    float rate = Car->BODY._Mass * 9.80665 * Car->Cycle2Sec;    // our name
    sceVu0FVECTOR vec;

    sceVu0ScaleVector(vec, Car->BODY.WorldPowerKGF, rate);
    sceVu0AddVector(Car->BODY.VectorMpS, Car->BODY.VectorMpS, vec);
}

/*
================
GetWorldMoment

Adds up the moments of this cycle. With flag 0x20 there are none.
================
*/
static void GetWorldMoment(StCAROBJ *Car)
{
    if (Car->Flag & 0x20) {
        sceVu0CopyVector(Car->BODY.WorldMomentKGF, VECTOR_ZERO);
    } else {
        TotalImpact2TotalMoment(Car->BODY.WorldMomentKGF, &Car->IMPACT);
    }
}

/*
================
PlusKakusokudo2Shisei

Turns the car by its speed of turning (Kakusokudo) for one cycle
================
*/
static void PlusKakusokudo2Shisei(StCAROBJ *Car)
{
    sceVu0FVECTOR vec;
    sceVu0FVECTOR qrt;

    sceVu0ScaleVector(vec, Car->BODY.KakusokudoRpS, 0.5f);
    MultQuaternion(qrt, vec, Car->BODY.Quaternion);
    sceVu0ScaleVector(qrt, qrt, Car->Cycle2Sec);
    sceVu0AddVector(qrt, Car->BODY.Quaternion, qrt);
    NormalizeQuaternion(Car->BODY.Quaternion, qrt);
}

/*
================
CalculateKakukasokudo

How fast the turning changes (Kakukasokudo): the moment, less that of the turning body itself, by the inertia
================
*/
static void CalculateKakukasokudo(StCAROBJ *Car)
{
    sceVu0FVECTOR vec;

    sceVu0ApplyMatrix(vec, Car->BODY.KanseiTensor, Car->BODY.KakusokudoRpS);
    sceVu0OuterProduct(vec, Car->BODY.KakusokudoRpS, vec);
    sceVu0SubVector(vec, Car->BODY.WorldMomentKGF, vec);
    sceVu0ApplyMatrix(Car->BODY.KakukasokudoRpS, Car->BODY.KanseiITensor, vec);
}

/*
================
PlusKakukasokudo2Kakusokudo

Changes the speed of turning for one cycle and takes 0.3 % of it away
================
*/
static void PlusKakukasokudo2Kakusokudo(StCAROBJ *Car)
{
    sceVu0FVECTOR vec;

    sceVu0ScaleVector(vec, Car->BODY.KakukasokudoRpS, Car->Cycle2Sec);
    sceVu0AddVector(vec, Car->BODY.KakusokudoRpS, vec);
    sceVu0ScaleVector(Car->BODY.KakusokudoRpS, vec, 0.997f);
}

/*
================
PlusVector2BodyPosition

Moves the car by its speed for one cycle
================
*/
static void PlusVector2BodyPosition(StCAROBJ *Car)
{
    sceVu0FVECTOR vec;

    sceVu0ScaleVector(vec, Car->BODY.VectorMpS, Car->Cycle2Sec);
    sceVu0AddVector(Car->POS.GravityPosition, Car->POS.GravityPosition, vec);
}

/*
================
GetSquareGroundPosition

Where the four wheels stand on the even ground, straight below or above their places Offset on a car at BasePos that is turned by Sisei
================
*/
static void GetSquareGroundPosition(sceVu0FVECTOR *Ground, float *BasePos, sceVu0FVECTOR *Offset, float *Sisei)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        sceVu0FVECTOR pos;    // our name
        sceVu0FVECTOR vec;    // our name

        ApplyQuaternion(pos, Sisei, Offset[ii]);
        sceVu0AddVector(pos, BasePos, pos);
        sceVu0SubVector(vec, pos, DEFAULT_GROUND.Normal);
        GetCrossGround(Ground[ii], pos, vec, &DEFAULT_GROUND);
        Ground[ii][3] = 0.0f;
    }
}

/*
================
GetBasePosition

Where the car is when its four wheels stand at Ground: the average of what each of them says
================
*/
static void GetBasePosition(float *Pos, sceVu0FVECTOR *Ground, sceVu0FVECTOR *Offset, float *Sisei)
{
    sceVu0FVECTOR ave;
    int ii;

    sceVu0CopyVector(ave, VECTOR_ZERO);
    for (ii = 0; ii < 4; ii++) {
        sceVu0FVECTOR vec;    // our name

        ApplyQuaternion(vec, Sisei, Offset[ii]);
        sceVu0SubVector(vec, Ground[ii], vec);
        sceVu0AddVector(ave, ave, vec);
    }

    sceVu0DivVector(Pos, ave, 4.0f);
}

/*
================
GetMountPosition

Where the springs are fixed to the body (Mount) when the wheels stand at Ground. Offset leads from there to the wheels.
================
*/
static void GetMountPosition(sceVu0FVECTOR *Mount, sceVu0FVECTOR *Ground, sceVu0FVECTOR *Offset, float *Sisei)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        sceVu0FVECTOR vec;    // our name

        ApplyQuaternion(vec, Sisei, Offset[ii]);
        sceVu0SubVector(Mount[ii], Ground[ii], vec);
    }
}

/*
================
SquarePosition2AverageNormal

The normal of a square whose corners don't quite lie in one plane: the average of those at its four corners
================
*/
static void SquarePosition2AverageNormal(float *Normal, sceVu0FVECTOR *Edge)
{
    sceVu0FVECTOR nor;
    int ii;

    sceVu0CopyVector(nor, VECTOR_ZERO);
    for (ii = 0; ii < 4; ii++) {
        static int tbl[] = { 0, 1, 3, 2, 0, 1 };    // the corners one after the other, and the first two once more
        sceVu0FVECTOR op;        // our name
        sceVu0FVECTOR v1;        // our name
        sceVu0FVECTOR v2;        // our name
        int e0 = tbl[ii];        // our name
        int e1 = tbl[ii + 1];    // our name
        int e2 = tbl[ii + 2];    // our name

        sceVu0SubVector(v1, Edge[e1], Edge[e0]);
        sceVu0SubVector(v2, Edge[e2], Edge[e1]);
        sceVu0OuterProduct(op, v1, v2);
        sceVu0Normalize(op, op);
        sceVu0AddVector(nor, nor, op);
    }

    sceVu0Normalize(Normal, nor);
}

/*
================
ResetCarBodySisei

Puts a car onto the even ground, as its springs, hydraulics and tyres make it stand: it keeps its place and the direction that it looks to,
and gets its height and its slope. Four steps lead to them, each from the result of the one before.
================
*/
void ResetCarBodySisei(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;
    sceVu0FVECTOR off[4];
    sceVu0FVECTOR len[4];
    sceVu0FVECTOR pos;
    sceVu0FVECTOR sisei;
    float min = -10.0f;
    int ii;

    SetupOffsetParameter(car);
    SetupShiseiParameter(car);
    sceVu0CopyVector(pos, car->POS.GravityPosition);
    {
        sceVu0FVECTOR vec;    // our name

        ApplyQuaternion(vec, car->BODY.Quaternion, VECTOR_Z_NOR);
        vec[1] = 0.0f;
        sceVu0Normalize(vec, vec);
        VectorArc2Quaternion(sisei, VECTOR_Z_NOR, vec);
    }

    // no wheel stands higher than the lowest corner of the body
    for (ii = 0; ii < 4; ii++) {
        float hh = car->POS.EdgeOffset[ii][1];

        if (min < hh) {
            min = hh;
        }
    }

    for (ii = 0; ii < 4; ii++) {
        StCARSUS *sus = &car->SUS[ii];    // our name
        float hh = sus->SuspentionLen + sus->AdjusterLen + car->HYD[ii].Length;

        sceVu0ScaleVector(len[ii], sus->Normal, hh);
        sceVu0AddVector(off[ii], car->POS.MountOffset[ii], len[ii]);
        off[ii][1] += car->MODEL.TireRadius[ii];
        if (off[ii][1] < min) {
            off[ii][1] = min;
        }
    }

    for (ii = 0; ii < 4; ii++) {
        sceVu0FVECTOR ground[4];    // our name
        sceVu0FVECTOR mount[4];     // our name
        sceVu0FVECTOR up;           // our name
        sceVu0FVECTOR nor;          // our name
        sceVu0FVECTOR qrt;          // our name

        GetSquareGroundPosition(ground, pos, off, sisei);
        GetBasePosition(pos, ground, off, sisei);
        GetMountPosition(mount, ground, len, sisei);

        ApplyQuaternion(up, sisei, VECTOR_MY_NOR);
        SquarePosition2AverageNormal(nor, mount);
        VectorArc2Quaternion(qrt, up, nor);
        MultQuaternion(sisei, qrt, sisei);
    }

    NormalizeQuaternion(car->BODY.Quaternion, sisei);
    sceVu0CopyVector(car->POS.GravityPosition, pos);
}

/*
================
ExCarBody

Moves the body of a car on by one cycle
================
*/
void ExCarBody(void *Car)
{
    CarShiseiAdjuster1(Car);
    GetWorldMoment(Car);
    CalculateKakukasokudo(Car);
    PlusKakusokudo2Shisei(Car);
    CarShiseiAdjuster2(Car);
    SetupShiseiParameter(Car);
    PlusKakukasokudo2Kakusokudo(Car);

    GetWorldPower(Car);
    PlusAeroForce2Vector(Car);
    PlusGravity2Vector(Car);
    PlusWorldPower2Vector(Car);
    CarVectorAdjuster(Car);
    PlusVector2BodyPosition(Car);
    SetupIchiParameter(Car);
}

/*
================
ResetCarBody

Stops a car
================
*/
void ResetCarBody(void *Car)
{
    sceVu0CopyVector(((StCAROBJ *) Car)->BODY.KakusokudoRpS, VECTOR_ZERO);
    sceVu0CopyVector(((StCAROBJ *) Car)->BODY.VectorMpS, VECTOR_ZERO);
}

/*
================
InitCarBody
================
*/
void InitCarBody(void *Car)
{
    ResetCarBody(Car);
}
