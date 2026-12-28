// mathu.h -- lengths of vectors, worked out by vector unit 0. The original has these two inline functions in this header; their names are ours

#ifndef MATHU_H
#define MATHU_H

/*
================
vecDistance

The distance between two points, StVector4 or sceVu0FVECTOR. It leaves out w.
================
*/
static inline float vecDistance(const void *v1, const void *v2)    // our name
{
    float dist;    // our name

    // v2 - v1, its three squares, their sum, and the root of it
    __asm__ __volatile__("\n\
        lqc2        $vf4, 0(%1)\n\
        lqc2        $vf5, 0(%2)\n\
        vsub.xyz    $vf5, $vf5, $vf4\n\
        vmul.xyz    $vf4, $vf5, $vf5\n\
        vmr32.xy    $vf5, $vf4\n\
        vmr32.x     $vf6, $vf5\n\
        vadd.x      $vf7, $vf4, $vf5\n\
        vadd.x      $vf5, $vf6, $vf7\n\
        vsqrt       Q, $vf5x\n\
        vwaitq\n\
        cfc2        $2, $vi22\n\
        mtc1        $2, %0" : "=f" (dist) : "r" (v1), "r" (v2) : "$2");
    return dist;
}

/*
================
vecLength
================
*/
static inline float vecLength(const void *v)    // our name
{
    return vecDistance(fvZero, v);
}

#endif
