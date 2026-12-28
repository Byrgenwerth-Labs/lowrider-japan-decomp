// 1carhand.c -- the steering of a car
//
// Target is where the player holds the steering wheel, -1 to 1 with a digital pad; Dakaku is the angle of the front wheels, DispDakaku the one that
// they are drawn with.

#include "common.h"

static void GetDigSTEERING(StCAROBJ *Car, StSTEER *Table, float Response);
static void DigitalSteeringControl(StCAROBJ *Car);
static void DirectSteeringControl(StCAROBJ *Car);
static void GetDakaku2Matrix(StCAROBJ *Car);
static void ExDispDakaku(StCAROBJ *Car);
static StSTEER GRIP_STEER_TBL = { 1.0f, 1.0f, 2.0f };

/*
================
GetDigSTEERING

Turns the steering with the buttons left and right of a digital pad. It goes faster when the wheels are still turned the other way (Kiri), until both
buttons are let go, and comes back to the middle on its own. Response is the step for a picture.
================
*/
static void GetDigSTEERING(StCAROBJ *Car, StSTEER *Table, float Response)
{
    float tar = Car->HAND.Target;
    float kir = Table->Kiri * Response;
    float nor = Table->Normal * Response;

    if (Car->PAD.IsDigRIGHT) {
        if (tar < 0.0f) {
            Car->PAD.IsKIRIKAESHI = 1;
        }
        if (Car->PAD.IsKIRIKAESHI) {
            tar += kir;
        } else {
            tar += nor;
        }
        if (tar > 1.0) {
            tar = 1.0f;
        }
    } else if (Car->PAD.IsDigLEFT) {
        if (tar > 0.0f) {
            Car->PAD.IsKIRIKAESHI = 1;
        }
        if (Car->PAD.IsKIRIKAESHI) {
            tar -= kir;
        } else {
            tar -= nor;
        }
        if (tar < -1.0) {
            tar = -1.0f;
        }
    } else {
        float cen = 0.0f;
        float res = Table->Center * Response;

        Car->PAD.IsKIRIKAESHI = 0;
        if (tar < cen) {
            tar += res;
            if (tar > cen) {
                tar = cen;
            }
        } else {
            tar -= res;
            if (tar < cen) {
                tar = cen;
            }
        }
    }
    Car->HAND.Target = tar;
}

/*
================
DigitalSteeringControl

The wheels turn by up to 30 degrees, as the buttons say
================
*/
static void DigitalSteeringControl(StCAROBJ *Car)
{
    GetDigSTEERING(Car, &GRIP_STEER_TBL, 0.03f);
    Car->HAND.Dakaku = Car->HAND.Target * (30.0 * M_PI / 180.0);
}

/*
================
DirectSteeringControl

Target is the angle itself, up to 30 degrees
================
*/
static void DirectSteeringControl(StCAROBJ *Car)
{
    float dd = Car->HAND.Target;

    if (dd < -30.0 * M_PI / 180.0) {
        dd = -30.0 * M_PI / 180.0;
    } else if (dd > 30.0 * M_PI / 180.0) {
        dd = 30.0 * M_PI / 180.0;
    }
    Car->HAND.Dakaku = dd;
}

/*
================
GetDakaku2Matrix

Works out the rotations that belong to the angle
================
*/
static void GetDakaku2Matrix(StCAROBJ *Car)
{
    RadianXYZ2Quaternion(Car->HAND.Quaternion, 0.0f, Car->HAND.Dakaku, 0.0f);
    InversQuaternion(Car->HAND.IQuaternion, Car->HAND.Quaternion);
    Quaternion2Matrix(Car->HAND.Matrix, Car->HAND.Quaternion);
    sceVu0InversMatrix(Car->HAND.IMatrix, Car->HAND.Matrix);
    RadianXYZ2Quaternion(Car->HAND.DispQuaternion, 0.0f, Car->HAND.DispDakaku, 0.0f);
}

/*
================
ExDispDakaku

The angle for the picture follows the true one, a fifth of the way each time, and stops at 25 degrees
================
*/
static void ExDispDakaku(StCAROBJ *Car)
{
    float now = Car->HAND.Dakaku * 0.2;        // our name
    float old = Car->HAND.DispDakaku * 0.8;    // our name
    float dd = now + old;

    if (dd < -25.0 * M_PI / 180.0) {
        dd = -25.0 * M_PI / 180.0;
    } else if (dd > 25.0 * M_PI / 180.0) {
        dd = 25.0 * M_PI / 180.0;
    }
    Car->HAND.DispDakaku = dd;
}

/*
================
SetHandringDirect

From now on Target is an angle, which another part of the game sets
================
*/
void SetHandringDirect(void *Car)
{
    ((StCAROBJ *) Car)->PAD.HandringPadType = TYPE_DIRECT;
}

/*
================
SetHandringDigital

From now on the buttons of the pad steer
================
*/
void SetHandringDigital(void *Car)
{
    ((StCAROBJ *) Car)->PAD.HandringPadType = TYPE_DIGITAL;
}

/*
================
ExCarHandring

Turns the front wheels for this picture. An analog pad is treated like a digital one.
================
*/
void ExCarHandring(void *Car)
{
    switch (((StCAROBJ *) Car)->PAD.HandringPadType) {
    case TYPE_ANALOG:
        DigitalSteeringControl(Car);
        break;
    default:
    case TYPE_DIGITAL:
        DigitalSteeringControl(Car);
        break;
    case TYPE_DIRECT:
        DirectSteeringControl(Car);
        break;
    }

    ExDispDakaku(Car);
    GetDakaku2Matrix(Car);
}

/*
================
InitCarHandring
================
*/
void InitCarHandring(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    car->HAND.Dakaku = 0.0f;
}
