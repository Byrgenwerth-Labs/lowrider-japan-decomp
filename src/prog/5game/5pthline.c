// 5pthline.c -- paths of a scene: lines of points that cameras and objects follow

#include "common.h"

/*
================
GetPathData

Finds path number getNum of a scene. The points stay where they are, in the scene's pack.
================
*/
int GetPathData(StSG *targetSG, StScnPath_5 *pPath, int getNum)
{
    int *pp;

    pp = Pack_getAt(&targetSG->tPackPath, getNum);

    pPath->flag = pp[0];
    pPath->num_point = pp[1];
    pPath->node_size = pp[2];
    pPath->data_size = pp[3];
    pPath->data = (float *) (pp + 4);

    return 1;
}

/*
================
GetPathDataNum
================
*/
int GetPathDataNum(StSG *targetSG)
{
    return targetSG->tPackPath.num;
}

/*
================
GetPointNum
================
*/
int GetPointNum(StScnPath_5 *pathLine)
{
    return pathLine->num_point;
}

/*
================
GetPointPosition

A coordinate that the path doesn't have is 0
================
*/
StVector3 GetPointPosition(StScnPath_5 *pathLine, int pointNum)
{
    StVector3 position;
    unsigned int index;

    index = pointNum * (pathLine->node_size / sizeof(float));

    position.x = 0.0f;
    if (pathLine->flag & 0x1) {
        position.x = pathLine->data[index];
    }
    position.y = 0.0f;
    if (pathLine->flag & 0x2) {
        position.y = pathLine->data[index + 1];
    }
    position.z = 0.0f;
    if (pathLine->flag & 0x4) {
        position.z = pathLine->data[index + 2];
    }

    return position;
}
