// mem.c -- the memory: fixed buffers, heaps and Qalloc()

#include "common.h"

char cSPR_EMU_RAM[8192];
StMem tMemDef;
static int HeapSize;
static void *HeapTOP_org;
static void *HeapTOP;
static void *pHeapBOTTOM;
static StMemLink *tHeapLef;
static StMemLink *tHeapUse;

/*
================
Mem_init

Divides the memory between the program and its stack: two buffers each for text without and with kanji and for sprites, the memory of Qalloc(), and that
of EazyHeap_Top(). guess: what `fix` stands for. malloc_buf_size isn't used.
================
*/
void Mem_init(u_int heap_top, u_int stack_top, u_int malloc_buf_size, u_int sprite_work_size, u_int fix_work_size, u_int kanji_work_size, u_int user_alloc_size, u_int heap_tmp_size)
{
    tMemDef.sprite_size = sprite_work_size;
    tMemDef.fix_size = fix_work_size;
    tMemDef.kanji_size = kanji_work_size;
    tMemDef.qalloc_size = user_alloc_size;
    tMemDef.heap_alloc_size = heap_tmp_size;
    tMemDef.heap_top = heap_top;
    tMemDef.heap_size = stack_top - heap_top;
    ptrSprRam = (void *) 0x70000000;

    tMemDef.fix_buff[0] = (void *) heap_top;
    tMemDef.fix_buff[1] = tMemDef.fix_buff[0] + fix_work_size;
    tMemDef.kanji_buff[0] = tMemDef.fix_buff[1] + fix_work_size;
    tMemDef.kanji_buff[1] = tMemDef.kanji_buff[0] + kanji_work_size;
    tMemDef.sprite_buff[0] = tMemDef.kanji_buff[1] + kanji_work_size;
    tMemDef.sprite_buff[1] = tMemDef.sprite_buff[0] + sprite_work_size;
    tMemDef.qalloc_top = tMemDef.sprite_buff[1] + sprite_work_size;
    tMemDef.heap_alloc_top = tMemDef.qalloc_top + user_alloc_size;

    EazyHeap_Init(tMemDef.heap_alloc_top, heap_tmp_size);
    Qalloc_init(tMemDef.qalloc_top, tMemDef.qalloc_size);
}

/*
================
Mem_getQallocBuff

Returns where the memory of Qalloc() begins
================
*/
void *Mem_getQallocBuff(void)
{
    return tMemDef.qalloc_top;
}

/*
================
Mem_getKanjiBuff

Returns one of the two buffers for text with kanji
================
*/
void *Mem_getKanjiBuff(int id)
{
    return tMemDef.kanji_buff[id];
}

/*
================
Mem_getSpriteBuffSize

Returns the size of a buffer for sprites
================
*/
int Mem_getSpriteBuffSize(void)
{
    return tMemDef.sprite_size;
}

/*
================
Malloc

Allocates memory of the C library
================
*/
void *Malloc(u_int size)
{
    void *ptr;    // our name

    ptr = malloc(size);
    return ptr;
}

/*
================
Free

Frees memory of Malloc()
================
*/
void Free(void *ptr)
{
    free(ptr);
}

/*
================
EazyHeap_Init

Begins with an empty heap of size bytes at Addr. Pieces are taken from both of its ends, and nothing can be freed but everything at once.
================
*/
void EazyHeap_Init(void *Addr, int size)
{
    HeapSize = size;
    HeapTOP_org = Addr;
    EazyHeap_Reset();
}

/*
================
EazyHeap_Reset

Frees all of the heap
================
*/
void EazyHeap_Reset(void)
{
    HeapTOP = HeapTOP_org;
    pHeapBOTTOM = HeapTOP_org + HeapSize - 16;
}

/*
================
EazyHeap_Top

Takes Size bytes from the front end of the heap. It doesn't ask whether there are so many left.
================
*/
void *EazyHeap_Top(u_int Size)
{
    void *tag;

    tag = HeapTOP;
    HeapTOP = tag + ((Size + 3) & ~3);
    return tag;
}

/*
================
EazyHeap_Tail

Takes Size bytes from the back end of the heap, just as unchecked
================
*/
void *EazyHeap_Tail(u_int Size)
{
    void *ret;

    ret = pHeapBOTTOM - ((Size + 3) & ~3);
    pHeapBOTTOM = ret;
    return ret;
}

/*
================
EazyHeap_GetTop

Returns where the next piece from the front end will begin
================
*/
void *EazyHeap_GetTop(void)
{
    return HeapTOP;
}

/*
================
EazyHeap_GetTail

Returns where the last piece from the back end begins
================
*/
void *EazyHeap_GetTail(void)
{
    return pHeapBOTTOM;
}

/*
================
Qalloc_init

Begins with all of the memory of Qalloc() free: Size bytes at Top. The list of free pieces has a head without any memory, so that a piece always has
one in front of it.
================
*/
void Qalloc_init(void *Top, u_int Size)
{
    StMemLink *Top_link;    // our name

    tHeapLef = Top;
    Top_link = Top;
    Top_link->Tag = Top_link + 1;
    Top_link->Size = 0;
    Top_link->align = 16;
    Top_link->ret_addr = NULL;
    tHeapUse = NULL;
    Top_link++;
    Top_link->Size = Size - sizeof(StMemLink);
    Top_link->Tag = NULL;
}

/*
================
Qalloc

Allocates Size bytes on a multiple of 16, in the first free piece that is large enough. Returns NULL if there is none.
================
*/
void *Qalloc(u_int Size)
{
    StMemLink *Oya;
    StMemLink *Ko;
    StMemLink *List;
    int qsize;
    int ii;

    qsize = (Size + sizeof(StMemLink) + 15) & ~15;
    Oya = tHeapLef;
    Ko = Oya->Tag;
    while (Ko) {
        ii = Ko->Size - qsize;
        if (ii >= 0) {
            if (ii >= sizeof(StMemLink) * 2) {
                List = (StMemLink *) ((char *) Ko + qsize);
                List->Tag = Ko->Tag;
                List->Size = ii;
                Ko->Size = qsize;
            } else {    // too little left for a piece of its own
                List = Ko->Tag;
            }
            Oya->Tag = List;
            Ko->Tag = tHeapUse;
            tHeapUse = Ko;
            return Ko + 1;
        }

        Oya = Ko;
        Ko = Ko->Tag;
    }
    return NULL;
}

/*
================
Qfree

Frees memory of Qalloc() and joins it with what is free on both sides. An address that Qalloc() didn't return does nothing.
================
*/
void Qfree(void *Addr)
{
    StMemLink *Oya;
    StMemLink *Ko;
    StMemLink *List;

    List = (StMemLink *) Addr - 1;
    Oya = (StMemLink *) &tHeapUse;
    Ko = Oya->Tag;
    while (Ko) {
        if (Ko == List) {
            goto found;
        }
        Oya = Ko;
        Ko = Ko->Tag;
    }
    return;

found:
    Oya->Tag = List->Tag;
    Oya = (StMemLink *) &tHeapLef;
    while ((Ko = Oya->Tag)) {
        if (List < Ko) {
            if (List == (StMemLink *) ((char *) Oya + Oya->Size)) {
                Oya->Size += List->Size;
                List = Oya;
            } else {
                Oya->Tag = List;
            }
            if (Ko == (StMemLink *) ((char *) List + List->Size)) {
                List->Size += Ko->Size;
                List->Tag = Ko->Tag;
            } else {
                List->Tag = Ko;
            }
            return;
        }

        Oya = Ko;
    }
    tHeapLef = List;    // BUG: a piece behind all the free ones takes the place of the whole list
    List->Tag = NULL;
}

/*
================
Qmem_report

Empty in this release
================
*/
void Qmem_report(void)
{
}

/*
================
Malloc_report

Empty in this release
================
*/
void Malloc_report(void)
{
}

void *ptrSprRam;

/*
================
Mem_getFixBuff

Returns one of the two buffers for text without kanji
================
*/
void *Mem_getFixBuff(int id)
{
    return tMemDef.fix_buff[id];
}

/*
================
Mem_getSpriteBuff

Returns one of the two buffers for sprites
================
*/
void *Mem_getSpriteBuff(int id)
{
    return tMemDef.sprite_buff[id];
}
