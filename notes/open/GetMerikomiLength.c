// GetMerikomiLength (prog/1test/1carhit.c, 332 bytes): 4 of 83 instructions differ, the order in which two values are loaded
//
// OPEN: the first row of `line` is loaded as [aa][0], [bb][0], [bb][2], [aa][2] in the original and as [aa][2], [bb][0], [bb][2], [aa][0] here;
// everything else and the records are the same. Tried without another result: one list of four values instead of two rows, pointers for the rows,
// `*Square[aa]` and the like for the elements, NUM[nn][0] in place of aa, the table inside the block and in front of it, an early return, `len` set
// in its declaration and behind it, other forms of the call behind it (about 230 combinations), and more declarations in front of the function.
/*
================
GetMerikomiLength

How deep Point is inside of a square, from its nearest side, seen from above, or -1 when no side is found. Nor becomes the direction out of it
================
*/
static float GetMerikomiLength(float *Nor, sceVu0FVECTOR *Square, float *Point)
{
    int nn = GetHoukouNumberXZ(Square, Point, 4);

    if (nn < 0) {
        return -1.0f;
    } else {
        static int NUM[4][2] = { { 0, 1 }, { 1, 2 }, { 2, 3 }, { 3, 0 } };
        int aa = NUM[nn][0];
        int bb = NUM[nn][1];
        float point[2] = { Point[0], Point[2] };
        float line[2][2] = { { Square[aa][0], Square[aa][2] }, { Square[bb][0], Square[bb][2] } };
        float len;
        sceVu0FVECTOR vec;

        len = GetLengthPoint2Line(point, line);
        sceVu0SubVector(vec, Square[bb], Square[aa]);
        sceVu0ApplyMatrix(vec, MATRIX_Y90, vec);
        vec[1] = 0.0f;
        sceVu0Normalize(Nor, vec);
        return len;
    }
}
