// sg.h -- what a scene has of animations. The original has these two inline functions in this header; their names are ours

#ifndef SG_H
#define SG_H

/*
================
SG_getAnimNum

How many animations the scene has
================
*/
static inline int SG_getAnimNum(StSG *sg)    // our name
{
    return sg->tPackKF.num;
}

/*
================
SG_getAnimFile

The file of one of the scene's animations, for MKF_init()
================
*/
static inline int *SG_getAnimFile(StSG *sg, int anim)    // our name
{
    return Pack_getAt(&sg->tPackKF, anim);
}

#endif
