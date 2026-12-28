// GetPointFrontPaint (prog/1test/1parts.c, 52 bytes): 11 of 13 instructions differ
//
// The original works out the whole address of the element before it loads it (lui, addiu, addu, lh with offset 0), and here the compiler puts the
// lower half of the address into the load, as it does in the original in the 14 sister functions for the other tables. Only the two functions that
// read PT_FR_PAINT are like this, so something about this table or its address was different: with a static pointer to the table the shape is
// right, but then the address is loaded from memory (6 of 13 differ). Tried without success: about 190 forms with a pointer to the row or to the
// element, an index worked out before, casts to short *, sums of addresses, the test for the range in four forms, volatile.
// Nor does the declaration matter (static or not, with and without its length, declared before, 15 forms), or what stands in front of the function (300 versions).
// The compiler joins address and load only inside of one block, so a jump that is gone now stood between the two. With a pointer to the table that is
// set first, and a second assignment in one arm of the test for the range, everything is the original's but one `xori v0,v0,0` too many (14 for 13).
/*
================
GetPointFrontPaint

Returns the points for the picture on the front
================
*/
static int GetPointFrontPaint(int Kind)
{
    int nn;

    nn = tTitleSaveGame.tune_status.paint[0];
    return PT_FR_PAINT[nn < sizeof(PT_FR_PAINT) / sizeof(PT_FR_PAINT[0]) ? nn : sizeof(PT_FR_PAINT) / sizeof(PT_FR_PAINT[0]) - 1][Kind];
}
