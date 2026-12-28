// CheckCarAction_SideHop (prog/5game/5carctl.c, 412 bytes): 0 of 103 instructions differ, but one statement is a guess
/*
================
CheckCarAction_SideHop

Whether one side of the car has hopped while the other stood, and has done so before in the last three hops

OPEN: the result of the first CarCtrl_GetDebug() was used for something that left no instruction, probably a message for the developers. Without that 5 of 103 instructions
differ, which of two registers holds `pData` and which the 16 of PERF_DANCEEVENT_SIDESEESAW. What it was can't be seen: `side = CarCtrl_GetDebug();` gives all 103, and so does
`if (CarCtrl_GetDebug()) { ... }` around almost any assignment that nothing reads. An empty `if` doesn't, and neither does the same behind the second call.
================
*/
static int CheckCarAction_SideHop(int playerID, StSG *pSg, int touch, int change)
{
    int side = -1;
    int *pCheck;
    int *pData;
    int target;
    int listNumber;
    int sideCount;

    pCheck = DownCheck1;
    if (playerID == 1) {
        pCheck = DownCheck2;
    }
    if (!(touch & 0x0A) && (touch & 0x05)) {
        if (pCheck[1] == 1 || pCheck[3] == 1) {
            return 0;
        }
        if ((change & 0x0A) == 0x0A) {
            side = 1;
            pCheck[3] = pCheck[1] = 1;
        }
    } else if ((touch & 0x0A) && !(touch & 0x05)) {
        if (pCheck[0] == 1 || pCheck[2] == 1) {
            return 0;
        }
        if ((change & 0x05) == 0x05) {
            side = 0;
            pCheck[2] = pCheck[0] = 1;
        }
    }
    if (side == -1) {
        return 0;
    }

    pData = listInsertAt(pActionHistory, listLength(pActionHistory), sizeof(int));
    *pData = tDanceCtrl.play_mode;
    sideCount = 0;
    listNumber = listLength(pActionHistory);
    for (target = listNumber - 3; target < listNumber; target++) {
        int *pItem;    // our name

        if (target < 0) {
            break;
        }
        pItem = listItemAt(pActionHistory, target);
        if (*pItem == PERF_DANCEEVENT_SIDE_TO || *pItem == PERF_DANCEEVENT_SIDESEESAW) {
            sideCount++;
            side = CarCtrl_GetDebug();    // guess: something used the result
        }
        CarCtrl_GetDebug();
    }
    if (sideCount <= 0) {
        return 0;
    }
    return *pData;
}
