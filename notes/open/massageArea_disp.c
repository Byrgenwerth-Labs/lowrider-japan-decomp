// massageArea_disp (prog/menu/4areamap.c, 688 bytes): 13 of 172 instructions differ, the address of one text
//
// OPEN: one address. For the last text of case 5, tStg_msg[stageSel].sally_msg[msgCnt], the original loads the table's address with the member's
// offset into a register of its own and adds it as the last thing; for all the other texts, and here in this version, that is one instruction with
// the sum (lui at; addiu at; addu). So that register had a second use when the compiler joined the two, and nothing in the instructions or the
// records shows which. Tried: array[i] or array + i for each of the three levels and for the other texts, casts, the two arms the other way round, as
// a switch, with break, with a second condition that falls away, the same call in two arms, and up to 60 declarations more in front of the function:
// always these 13.
/*
================
massageArea_disp

Two lines of what the friend says, from the list that fits the moment (areaMap_progMsg).
================
*/
void massageArea_disp(void)
{
    switch (areaMap_progMsg) {
    case 1:
        if (tPerm[areaSel].msg_mode == 0) {
            isMsgLoop = StringLen_disp(-130, 75, &tAreaMap_msg[areaSel].fst_msg[msgCnt], 2);
        }
        break;
    case 2:
        isMsgLoop = StringLen_disp(-130, 75, &tAreaMap_msg[areaSel].nxt_msg[msgCnt], 2);
        break;
    case 3:
        isMsgLoop = StringLen_disp(-130, 75, &tAreaMap_msg[areaSel].addParts_msg[msgCnt], 2);
        break;
    case 4:
        if (tPerm[areaSel].stageMsg_mode[stageSel] == 1) {
            StringLen_disp(-130, 75, tAreaMap_msg[areaSel].tStg_msg[stageSel].cnd_msg, 2);
        } else if (tPerm[areaSel].stageMsg_mode[stageSel] == 0) {
            StringLen_disp(-130, 75, tAreaMap_msg[areaSel].tStg_msg[stageSel].nonCnd_msg, 2);
        } else {
            StringLen_disp(-130, 75, tAreaMap_msg[areaSel].eventNonCnd_msg, 2);
        }
        break;
    case 5:
        if (tTitleSaveGame.bobEvent[areaSel] == 1) {
            isMsgLoop = StringLen_disp(-130, 75, &tAreaMap_msg[areaSel].event_msg[msgCnt], 2);
        } else {
            isMsgLoop = StringLen_disp(-130, 75, &tAreaMap_msg[areaSel].tStg_msg[stageSel].sally_msg[msgCnt], 2);
        }
        break;
    case 6:
        isMsgLoop = StringLen_disp(-130, 75, &gldenClerMsg[msgCnt], 2);
        break;
    }
}
