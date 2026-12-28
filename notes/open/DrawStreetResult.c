// DrawStreetResult (prog/1test/1strsub.c, 64 bytes): 4 of 16 instructions differ, all registers
//
// The original keeps the address of StrInfo in $a0 and loads both members into $v0; here they are $v0, and $v1 and $v0. The records show a block
// with something in it that has no register, and line 293, right after the brace, works out the address of StrInfo, so it was a declaration with a
// value. With the two functions declared without a parameter list and called with &StrInfo as argument, the address lies in $a0 and 2 of 16 differ:
// the first load goes to $v1, where the original has $v0. That can only be when another instruction stood between the two while the registers were
// given out. Tried without success: a pointer, a const pointer, a pointer to the member, a copy of the member, both members as locals, a block of
// their own for them, extern declarations, a switch, the tests the other way round, and 448 combinations of these.
/*
================
DrawStreetResult

Writes the result. Nothing in the game calls it.
================
*/
void DrawStreetResult(void)
{
    if (StrInfo.IsDrawResult) {
        if (StrInfo.IsTraining) {
            DrawResultTraining();
        } else {
            DrawResultFan();
        }
    }
}
