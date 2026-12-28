// 1debug.c -- memory that is asked for with the file and the line, so that a message can say where it ran out

#include "common.h"

/*
================
_ASSERT

Empty: the message about a mistake is taken out of the finished game
================
*/
void _ASSERT(char *File, int Line)
{
}

/*
================
_mallocDEB

malloc() with a message when there is no memory left. Nothing in the game calls it.
================
*/
void *_mallocDEB(size_t Size, char *File, int Line)
{
    void *buff;

    buff = malloc(Size);
    if (!buff) {
        printf("malloc error\n");
        _ASSERT(File, Line);
    }
    return buff;
}

/*
================
_memalignDEB

The same for memalign()
================
*/
void *_memalignDEB(size_t Align, size_t Size, char *File, int Line)
{
    void *buff;

    buff = memalign(Align, Size);
    if (!buff) {
        printf("memalign error\n");
        _ASSERT(File, Line);
    }
    return buff;
}

/*
================
Qmalloc

Takes memory from the library's allocator for the graphics
================
*/
void *Qmalloc(size_t Size)
{
    return Qalloc(Size);
}

/*
================
_QmallocDEB

The same with a message when there is none left
================
*/
void *_QmallocDEB(size_t Size, char *File, int Line)
{
    void *buff;

    buff = Qmalloc(Size);
    if (!buff) {
        printf("Qalloc error\n");
        _ASSERT(File, Line);
    }
    return buff;
}

/*
================
Qmemalign

Takes memory with Align - 1 bytes more, but doesn't align it: that is left to the caller
================
*/
void *Qmemalign(size_t Align, size_t Size)
{
    size_t total;    // our name

    total = Size + Align - 1;
    return Qalloc(total);
}

/*
================
_QmemalignDEB

The same with a message when there is none left
================
*/
void *_QmemalignDEB(size_t Align, size_t Size, char *File, int Line)
{
    void *buff;

    buff = Qmemalign(Align, Size);
    if (!buff) {
        printf("memalign error\n");
        _ASSERT(File, Line);
    }
    return buff;
}

/*
================
QfreeX

Gives memory back that Qmalloc() took
================
*/
void QfreeX(void *Addr)
{
    Qfree(Addr);
}

/*
================
Quaternion2Katamuki

Returns by which angle something turned like this leans over. Nothing in the game calls it.
================
*/
float Quaternion2Katamuki(float *Qrt)
{
    sceVu0FVECTOR vec;

    ApplyQuaternion(vec, Qrt, VECTOR_Y_NOR);
    return VectorArcAngle(vec, VECTOR_Y_NOR);
}
