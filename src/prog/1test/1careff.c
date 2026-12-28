// 1careff.c -- the sounds of a car that hits the ground, and how hard it did

#include "common.h"

static void ResetHitPower(StCAROBJ *Car);

/*
================
SetPathlineOfCarobj

Names the scene, animation and object that hold a path for the car. The car isn't put on it yet.
================
*/
void SetPathlineOfCarobj(void *Car, void *SG, int Anime, int Object)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    car->EFFECT.SG = SG;
    car->EFFECT.AnimationNum = Anime;
    car->EFFECT.KeyframeobjNum = Object;
}

/*
================
ResetHitPower

Forgets how hard the wheels and corners hit the ground
================
*/
static void ResetHitPower(StCAROBJ *Car)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        Car->EFFECT.TireHitPower[ii] = 0.0f;
    }
    for (ii = 0; ii < 4; ii++) {    // BUG: there are 13 corners. The others keep the hardest hit that they ever had
        Car->EFFECT.EdgeHitPower[ii] = 0.0f;
    }
}

/*
================
ExBumpSound

Plays a sound for each wheel whose spring comes to its end, each wheel that touches the ground again and each corner of the body that hits it, the
louder and higher the faster it was. The speeds in km/h stay in EFFECT for a picture; without the flag 0x200 there is no sound.
================
*/
void ExBumpSound(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;
    int se_act = (car->Flag >> 9) & 1;
    int ii;

    if (car->Cycle == 0) {
        ResetHitPower(Car);
    }

    for (ii = 0; ii < 4; ii++) {
        int old;
        int now;

        now = car->BUMP.TIRE[ii].IsHIT;
        old = car->EFFECT.IsBump[ii];
        car->EFFECT.IsBump[ii] = now;
        if (!old && now == 1) {
            float speed = -VectorExtractLen(car->SUS[ii].MountGround->Normal, car->BUMP.TIRE[ii].SpeedMpS) * 3.6;

            speed -= 0.5;
            if (se_act && speed > 0.0f) {
                int vol = speed * 800.0f;
                int pit = -400.0f + speed * 100.0f;

                if (pit > 1000) {
                    pit = 1000;
                }
                if (pit < -300) {
                    pit = -300;
                }
                if (vol > 0x3FFF) {
                    vol = 0x3FFF;
                }
                if (vol < 0x2000) {
                    vol = 0x2000;
                }
                RequestSndCarSe2(0x13F02, vol, pit);
            }
        }

        old = car->EFFECT.IsSecchi[ii];
        now = car->SUS[ii].IsSECCHI;
        car->EFFECT.IsSecchi[ii] = now;
        if (!old && now == 1) {
            float speed = -VectorExtractLen(car->SUS[ii].MountGround->Normal, car->TIRE[ii].WorldInputVectorMpS) * 3.6;
            float over = speed - 10.0;    // our name

            if (se_act && over > 0.0f) {
                int vol = over * 800.0f;
                int pit = -1000.0f + over * 80.0f;

                if (pit < -1000) {
                    pit = -1000;
                }
                if (pit > 1000) {
                    pit = 1000;
                }
                if (vol > 0x3FFF) {
                    vol = 0x3FFF;
                }
                if (vol < 0x2000) {
                    vol = 0x2000;
                }
                RequestSndCarSe2(0x13F01, vol, pit);
            }
            if (car->EFFECT.TireHitPower[ii] < speed) {
                car->EFFECT.TireHitPower[ii] = speed;
            }
        }
    }

    for (ii = 0; ii < 13; ii++) {
        int now = car->BUMP.EDGE[ii].IsHIT;
        int old = car->EFFECT.IsEdgeHit[ii];
        float speed = -VectorExtractLen(DEFAULT_GROUND.Normal, car->BUMP.EDGE[ii].SpeedMpS) * 3.6;

        car->EFFECT.IsEdgeHit[ii] = now;
        if (!old && now == 1) {
            float over = speed - 3.0;    // our name

            if (over > 0.0f && se_act) {
                int vol = over * 1000.0f;
                int pit = -1500.0f + over * 200.0f;

                if (pit < -1000) {
                    pit = -1000;
                }
                if (pit > 1500) {
                    pit = 1500;
                }
                if (vol > 0x3FFF) {
                    vol = 0x3FFF;
                }
                if (vol < 0x1000) {
                    vol = 0x1000;
                }
                RequestSndCarSe2(0x13F00, vol, pit);
            }
            if (car->EFFECT.EdgeHitPower[ii] < speed) {
                car->EFFECT.EdgeHitPower[ii] = speed;
            }
        }
    }
}
