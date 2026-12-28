// CheckCarAction_FourHop (prog/5game/5carctl.c, 288 bytes): 4 of 72 instructions differ, with a guess in the place of code that the compiler dropped
/*
================
CheckCarAction_FourHop

Whether the car has hopped with all four wheels at once

OPEN: `Is3Front` and `Is3Rear` are 0 at the start, nothing sets them, and yet the original asks for them at the end. So something in the block behind
`if (!(touch & 0x0F))` set them that left no instruction; its lines, 701 to 728, are empty, and the records have a variable there without a name. Without it 36 of 72
instructions differ. A loop that never runs and counts, with two questions about its counters, as it stands here, gives all but 4 (which of the two flags lies in which
register, and the target of one branch), but that is only one of many things that would do the same.
================
*/
int CheckCarAction_FourHop(int playerID, StSG *pSg, int touch, int change)
{
    int listNumber;
    int *pData;
    int *pCheck;
    int Is3Front = 0;
    int Is3Rear = 0;
    int hit = 0;

    pCheck = DownCheck1;
    if (playerID == 1) {
        pCheck = DownCheck2;
    }
    if (!(touch & 0x0F)) {
        int front = 0;
        int rear = 0;
        int cnt;

        for (cnt = 0; cnt < 0; cnt++) {
            rear++;
            front++;
        }
        if (rear == 3) {
            Is3Rear = 1;
        }
        if (front == 3) {
            Is3Front = 1;
        }

        if (pCheck[1] == 1 || pCheck[0] == 1 || pCheck[3] == 1 || pCheck[2] == 1) {
            return 0;
        }
        if ((change & 0x0C) && (change & 0x03)) {
            hit = 1;
            pCheck[1] = pCheck[0] = 1;
            pCheck[3] = pCheck[2] = 1;
        }
    }
    if (hit != 1) {
        return 0;
    }

    listNumber = listLength(pActionHistory);
    if (Is3Front) {
        pData = listInsertAt(pActionHistory, listNumber, sizeof(int));
        *pData = PERF_DANCEEVENT_SHRIMPBACK;
    } else if (Is3Rear) {
        pData = listInsertAt(pActionHistory, listNumber, sizeof(int));
        *pData = PERF_DANCEEVENT_BUNNYHOP;
    } else {
        pData = listInsertAt(pActionHistory, listNumber, sizeof(int));
        *pData = PERF_DANCEEVENT_FOURWHEELHOP;
    }
    return *pData;
}
