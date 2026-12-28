// monitor.c -- the names of the area and of the course that is being played, for the screens

#include "common.h"

static char currentCourseName[64];

/*
================
Monitor_CurrentAreaName
================
*/
char *Monitor_CurrentAreaName(void)
{
    return GameTable_GetAreaName(TableInterface_CurrentArea());
}

/*
================
Monitor_CurrentStageName
================
*/
char *Monitor_CurrentStageName(void)
{
    return GameTable_GetCourseName(TableInterface_CurrentCourseID());
}

/*
================
Monitor_CurrentCourseName

The area and the stage with a space between them, in a buffer that the next call overwrites
================
*/
char *Monitor_CurrentCourseName(void)
{
    char *pStageName;
    char *pAreaName;
    char *pPoint;

    pPoint = currentCourseName;

    memset(pPoint, 0, sizeof(currentCourseName));

    pAreaName = Monitor_CurrentAreaName();
    memcpy(pPoint, pAreaName, strlen(pAreaName));
    pPoint[strlen(pAreaName)] = ' ';

    pStageName = Monitor_CurrentStageName();
    strcat(pPoint + strlen(pAreaName) + 1, pStageName);

    return pPoint;
}

/*
================
Monitor_CarStatus

guess: it was to show the state of a player's car. Only the lookup of its parts is left.
================
*/
void Monitor_CarStatus(int playerID)
{
    int car = TableInterface_Car(playerID);    // our name

    TableInterface_Parts(car);
}
