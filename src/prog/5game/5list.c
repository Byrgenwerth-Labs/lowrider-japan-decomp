// 5list.c -- lists of things of any kind, linked in both directions
//
// The entries form a ring with one at its start, `top`, that holds nothing. The list remembers the entry that was used last, `current`, so that a neighbour is found
// quickly. An entry's data are allocated by Qalloc() and belong to the list.

#include "common.h"

static void qsortItems(list *l, int left, int right, int (*func)());
static listdata *listItemPoint(list *l, int i);
static void itemSwap(list *l, int i, int j);

/*
================
makeNullList

Makes an empty list. Returns NULL when there is no memory.
================
*/
list *makeNullList(void)
{
    list *head;
    listdata *top;

    head = Qalloc(sizeof(list));
    if (!head) {
        return NULL;
    }
    top = Qalloc(sizeof(listdata));
    if (!top) {
        Qfree(head);
        return NULL;
    }
    head->top = top;
    head->length = 0;
    head->current = -1;
    head->currentPointer = top;
    top->next = top;
    top->before = top;
    top->data = NULL;
    return head;
}

/*
================
listLength

The number of entries
================
*/
int listLength(list *l)
{
    return l->length;
}

/*
================
listInsertAt

Allocates `size` bytes and inserts them as entry i. Returns their address, or NULL when i is no place in the list or there is no memory.
================
*/
void *listInsertAt(list *l, int i, size_t size)
{
    void *data;

    if (i < 0 || i > l->length) {
        return NULL;
    }
    data = Qalloc(size);
    if (!data) {
        return NULL;
    }
    if (listAddAt(l, i, data)) {
        Qfree(data);
        return NULL;
    }
    return data;
}

/*
================
listAddAt

Inserts data as entry i. Returns 0, or -1 when i is no place in the list or there is no memory.
================
*/
int listAddAt(list *l, int i, void *data)
{
    listdata *current;
    listdata *next;
    listdata *before;
    listdata *insertList;

    if (i < 0 || i > l->length) {
        return -1;
    }
    current = listItemPoint(l, i - 1);
    insertList = Qalloc(sizeof(listdata));
    if (!insertList) {
        return -1;
    }
    next = current->next;
    before = next->before;
    current->next = insertList;
    next->before = insertList;
    insertList->next = next;
    insertList->before = before;
    insertList->data = data;
    l->current = i;
    l->currentPointer = insertList;
    l->length++;
    return 0;
}

/*
================
listDeleteAt

Takes entry i out of the list and frees its data. Returns 0, or -1 when there is none.
================
*/
int listDeleteAt(list *l, int i)
{
    void *data;

    if (i < 0 || i >= l->length) {
        return -1;
    }
    data = listRemoveAt(l, i);
    if (!data) {
        return -1;
    }
    Qfree(data);
    return 0;
}

/*
================
listRemoveAt

Takes entry i out of the list and returns its data, which now belong to the caller, or NULL when there is no such entry
================
*/
void *listRemoveAt(list *l, int i)
{
    listdata *current;
    listdata *next;
    void *data;

    if (i < 0 || i >= l->length) {
        return NULL;
    }
    current = listItemPoint(l, i - 1);
    next = current->next;
    current->next = next->next;
    next->next->before = current;
    data = next->data;
    Qfree(next);
    l->current = i - 1;
    l->currentPointer = current;
    l->length--;
    return data;
}

/*
================
listItemAt

The data of entry i. There must be one.
================
*/
void *listItemAt(list *l, int i)
{
    listdata *current;

    if (i < 0 || i >= l->length) {
        EmergencyCall("listItem overflow\n", "5game/5list.c", 258);
        return NULL;
    }
    current = listItemPoint(l, i);
    l->current = i;
    l->currentPointer = current;
    return current->data;
}

/*
================
listItemPoint

Finds entry i, from the one that was used last or from the start of the ring, forwards or backwards, whichever is nearest. -1 is the start itself
================
*/
static listdata *listItemPoint(list *l, int i)
{
    listdata *current;

    if (i == l->current) {
        current = l->currentPointer;
    } else if (i >= abs(l->current - i) && abs(l->length - i) >= abs(l->current - i)) {
        current = l->currentPointer;
        if (i - l->current > 0) {
            i = i - l->current;
            while (i--) {
                current = current->next;
            }
        } else {
            i = l->current - i;
            while (i--) {
                current = current->before;
            }
        }
    } else {
        i++;
        current = l->top;
        if (i <= l->length - i) {
            while (i--) {
                current = current->next;
            }
        } else {
            i = l->length - i + 1;
            while (i--) {
                current = current->before;
            }
        }
    }
    return current;
}

/*
================
listDestroy

Frees the list with all its data
================
*/
int listDestroy(list *l)
{
    int i;

    i = listLength(l);
    while (i--) {
        listDeleteAt(l, i);
    }
    Qfree(l->top);
    listLength(l);
    Qfree(l);
    return 0;
}

/*
================
listReverse

Turns the order of the entries round
================
*/
int listReverse(list *l)
{
    int i;
    int j;
    listdata *current;
    listdata *tmp;

    j = listLength(l);
    for (i = 0, current = l->top; i <= j; i++, current = tmp) {
        tmp = current->next;
        current->next = current->before;
        current->before = tmp;
    }
    // BUG: the entry that was used last has the number length - 1 - current now
    l->current = l->length - l->current;
    return 0;
}

/*
================
listToArray

Copies all entries, `size` bytes each, one behind the other into `array`. Without one it is allocated.
Returns the array, or NULL when there is no memory.
================
*/
void *listToArray(list *l, size_t size, void *array)
{
    void *arrayp;
    int cnt;

    if (!array) {
        array = Qalloc(size * l->length);
        if (!array) {
            return NULL;
        }
    }
    arrayp = array;
    for (cnt = 0; cnt < l->length; cnt++) {
        memcpy(arrayp, listItemAt(l, cnt), size);
        arrayp += size;
    }
    return array;
}

/*
================
arrayToList

Makes a list with copies of the `nitems` elements of an array, `size` bytes each. Returns NULL when there is no memory.
================
*/
list *arrayToList(void *array, size_t size, unsigned int nitems)
{
    list *l;
    int cnt;
    void *data;

    l = makeNullList();
    for (cnt = 0; cnt < nitems; cnt++) {
        data = listInsertAt(l, cnt, size);
        if (!data) {
            listDestroy(l);
            return NULL;
        }
        memcpy(data, array, size);
        array += size;
    }
    return l;
}

/*
================
listConcatAt

Moves all entries of the second list into the first one, in front of its entry i. The second list is empty then. Returns 0, or -1 when i is no place in the list.
================
*/
int listConcatAt(list *l1, list *l2, int i)
{
    listdata *current;
    listdata *next;
    listdata *top;

    if (i < 0 || i > l1->length) {
        return -1;
    }
    if (listLength(l2) == 0) {
        return 0;
    }
    current = listItemPoint(l1, i - 1);
    if (!current) {
        return -1;
    }
    next = current->next;
    top = l2->top;
    current->next = top->next;
    next->before = top->before;
    top->next->before = current;
    top->before->next = next;
    l1->current = i - 1;
    l1->currentPointer = current;
    l1->length += l2->length;
    top->next = top;
    top->before = top;
    l2->current = -1;
    l2->currentPointer = top;
    l2->length = 0;
    return 0;
}

/*
================
listDivideAt

Moves entry i and all behind it into a new list, and returns that. Returns NULL when there is no such entry or no memory.
================
*/
list *listDivideAt(list *l, int i)
{
    list *divideList;
    listdata *current;
    listdata *newFirst;
    listdata *newLast;

    if (i < 0) {
        return NULL;
    }
    if (i >= l->length) {
        return NULL;
    }
    divideList = makeNullList();
    if (!divideList) {
        return NULL;
    }
    if (i == l->length) {
        return divideList;
    }
    current = listItemPoint(l, i - 1);
    newFirst = current->next;
    newLast = l->top->before;
    divideList->top->next = newFirst;
    divideList->top->before = newLast;
    newFirst->before = divideList->top;
    newLast->next = divideList->top;
    divideList->current = 0;
    divideList->currentPointer = divideList->top->next;
    divideList->length = l->length - i;
    current->next = l->top;
    l->top->before = current;
    l->current = i - 1;
    l->currentPointer = current;
    l->length = i;
    return divideList;
}

/*
================
listDuplicate

Makes a copy of the list and of its data, `size` bytes for each entry. Returns NULL when there is no memory.
================
*/
list *listDuplicate(list *l, size_t size)
{
    list *copyList;
    int i;
    int j;
    void *data;

    copyList = makeNullList();
    if (!copyList) {
        return NULL;
    }
    j = listLength(l);
    for (i = 0; i < j; i++) {
        data = listInsertAt(copyList, i, size);
        if (!data) {
            return NULL;
        }
        memcpy(data, listItemAt(l, i), size);
    }
    return copyList;
}

/*
================
listItemExchange

Exchanges the data of the entries i and j. Returns 0, or -1 when there is no such entry.
================
*/
int listItemExchange(list *l, int i, int j)
{
    listdata *currenti;
    listdata *currentj;
    void *data;

    if (i < 0) {
        return -1;
    }
    if (i >= l->length) {
        return -1;
    }
    if (j < 0) {
        return -1;
    }
    if (j >= l->length) {
        return -1;
    }
    if (i == j) {
        return 0;
    }
    currenti = listItemPoint(l, i);
    currentj = listItemPoint(l, j);
    data = currenti->data;
    currenti->data = currentj->data;
    currentj->data = data;
    return 0;
}

/*
================
listSort

Sorts the list. `func` gets the data of two entries and returns less than 0 when the first belongs in front of the second.
================
*/
void listSort(list *l, int (*func)())
{
    int length = l->length - 1;    // our name

    qsortItems(l, 0, length, func);
}

/*
================
qsortItems

Quicksort of the entries from `left` to `right`
================
*/
static void qsortItems(list *l, int left, int right, int (*func)())
{
    int cnt;
    int last;

    if (left >= right) {
        return;
    }
    itemSwap(l, left, (left + right) / 2);
    last = left;
    for (cnt = left + 1; cnt <= right; cnt++) {
        if (func(listItemAt(l, cnt), listItemAt(l, left)) < 0) {
            itemSwap(l, ++last, cnt);
        }
    }
    itemSwap(l, left, last);
    qsortItems(l, left, last - 1, func);
    qsortItems(l, last + 1, right, func);
}

/*
================
itemSwap

Exchanges the data of two entries
================
*/
static void itemSwap(list *l, int i, int j)
{
    listdata *item1;
    listdata *item2;
    void *tmpdata;

    item1 = listItemPoint(l, i);
    item2 = listItemPoint(l, j);
    tmpdata = item1->data;
    item1->data = item2->data;
    item2->data = tmpdata;
}

/*
================
listExecFunc

Calls `func` for each entry, with its data, its number and `pnt`, until it returns something else than 0. Returns the number of that entry, or the length.
================
*/
int listExecFunc(list *l, int (*func)(), void *pnt)
{
    int cnt;
    int length;
    listdata *item;

    length = l->length;
    item = l->top;
    for (cnt = 0; cnt < length; cnt++) {
        int ret;    // our name

        item = item->next;
        ret = func(item->data, cnt, pnt);
        if (ret) {
            break;
        }
    }
    return cnt;
}

/*
================
listExecFunc1

The same as listExecFunc(), but it begins with the entry behind entry `num` and goes round. `func` gets the number of its call.
================
*/
int listExecFunc1(list *l, int num, int (*func)(), void *pnt)
{
    int cnt;
    int length;
    listdata *item;

    length = l->length;
    item = listItemPoint(l, num);
    for (cnt = 0; cnt < length; cnt++) {
        int ret;    // our name

        item = item->next;
        ret = func(item->data, cnt, pnt);
        if (ret) {
            break;
        }
    }
    return cnt;
}

/*
================
listExecFunc2

The same as listExecFunc1(), but backwards from the entry in front of entry `num`
================
*/
int listExecFunc2(list *l, int num, int (*func)(), void *pnt)
{
    int cnt;
    int length;
    listdata *item;

    length = l->length;
    item = listItemPoint(l, num);
    for (cnt = 0; cnt < length; cnt++) {
        int ret;    // our name

        item = item->before;
        ret = func(item->data, cnt, pnt);
        if (ret) {
            break;
        }
    }
    return cnt;
}

/*
================
listSearch

Returns the number of the first entry for which `func` returns something else than 0, or the length of the list
================
*/
int listSearch(list *l, int (*func)(), void *pnt)
{
    int cnt;
    int length;
    listdata *item;

    length = l->length;
    item = l->top;
    for (cnt = 0; cnt < length; cnt++) {
        int ret;    // our name

        item = item->next;
        ret = func(item->data, cnt, pnt);
        if (ret) {
            break;
        }
    }
    return cnt;
}
