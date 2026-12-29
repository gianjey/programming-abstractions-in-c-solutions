/*
 * File: iterator.c
 * ----------------
 * This file implements the two interfaces iterator.h (for the
 * programs that step through a collection) and itertype.h (for
 * the packages that define a collection type).  The interfaces
 * are those of section 15.4 of the book; the implementation was
 * written for this repository and does not use a linked list.
 *
 * An iterator is a snapshot of the elements of a collection.
 * The elements are copied, one after the other, into a single
 * block of bytes that grows when it is full; since all the
 * elements of an iterator have the same size, element number i
 * begins i * width bytes from the start of the block.
 * StepIterator hands the copies out from the front, and only
 * has to remember how many it has already delivered.
 *
 * When the iterator has a comparison function, the block is
 * kept in increasing order at all times: a new element is
 * placed, by binary search, after every element that is not
 * greater than it, and the elements that follow are shifted up
 * to make room.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "cmpfn.h"
#include "iterator.h"
#include "itertype.h"

/*
 * Constant: CollectionMark
 * ------------------------
 * EnableIteration writes this value in the header of a
 * collection, and NewIterator refuses any argument that does
 * not carry it.  The value has no meaning; it only has to be
 * unlikely to turn up by accident.
 */

#define CollectionMark 0x5E7C0DE5UL

/*
 * Constant: FirstCapacity
 * -----------------------
 * This is the number of elements for which room is made when
 * the first element is added.  The capacity doubles afterwards.
 */

#define FirstCapacity 16

/*
 * Type: iteratorCDT
 * -----------------
 * This is the concrete type of an iterator.
 *
 *   store    -- the block with the copies (NULL until needed)
 *   width    -- size of one element in bytes
 *   count    -- number of elements stored
 *   capacity -- number of elements the block has room for
 *   next     -- index of the element StepIterator returns next
 *   order    -- comparison function, or UnsortedFn
 */

struct iteratorCDT {
    char *store;
    int width;
    int count, capacity;
    int next;
    cmpFnT order;
};

/* Private function prototypes */

static char *Slot(iteratorADT iterator, int index);
static void MakeRoom(iteratorADT iterator);
static int PlaceFor(iteratorADT iterator, void *ep);

/* Part 1 -- the iterator.h interface */

iteratorADT NewIterator(void *collection)
{
    iteratorHeaderT *header;

    header = collection;
    if (header == NULL || header->password != CollectionMark) {
        Error("NewIterator: The argument is not a collection type");
    }
    return (header->newFn(collection));
}

bool StepIterator(iteratorADT iterator, void *ep)
{
    if (iterator->next >= iterator->count) return (FALSE);
    memcpy(ep, Slot(iterator, iterator->next), iterator->width);
    iterator->next++;
    return (TRUE);
}

void FreeIterator(iteratorADT iterator)
{
    if (iterator->store != NULL) FreeBlock(iterator->store);
    FreeBlock(iterator);
}

/* Part 2 -- the itertype.h interface */

void EnableIteration(void *collection, newIteratorFnT newFn)
{
    iteratorHeaderT *header;

    header = collection;
    header->newFn = newFn;
    header->password = CollectionMark;
}

iteratorADT NewIteratorList(int size, cmpFnT cmpFn)
{
    iteratorADT iterator;

    iterator = New(iteratorADT);
    iterator->store = NULL;
    iterator->width = size;
    iterator->count = iterator->capacity = 0;
    iterator->next = 0;
    iterator->order = cmpFn;
    return (iterator);
}

void AddToIteratorList(iteratorADT iterator, void *ep)
{
    int place, moved;

    if (iterator->count == iterator->capacity) MakeRoom(iterator);
    place = PlaceFor(iterator, ep);
    moved = iterator->count - place;
    if (moved > 0) {
        memmove(Slot(iterator, place + 1), Slot(iterator, place),
                (size_t) moved * iterator->width);
    }
    memcpy(Slot(iterator, place), ep, iterator->width);
    iterator->count++;
}

/* Private functions */

/*
 * Function: Slot
 * Usage: address = Slot(iterator, index);
 * ---------------------------------------
 * This function returns the address of the element with the
 * given index inside the block of the iterator.
 */

static char *Slot(iteratorADT iterator, int index)
{
    return (iterator->store + (size_t) index * iterator->width);
}

/*
 * Function: MakeRoom
 * Usage: MakeRoom(iterator);
 * --------------------------
 * This function replaces the block of the iterator with a
 * larger one, to which the elements are moved.
 */

static void MakeRoom(iteratorADT iterator)
{
    char *larger;
    int capacity;

    capacity = (iterator->capacity == 0) ? FirstCapacity
                                         : 2 * iterator->capacity;
    larger = GetBlock((size_t) capacity * iterator->width);
    if (iterator->store != NULL) {
        memcpy(larger, iterator->store,
               (size_t) iterator->count * iterator->width);
        FreeBlock(iterator->store);
    }
    iterator->store = larger;
    iterator->capacity = capacity;
}

/*
 * Function: PlaceFor
 * Usage: index = PlaceFor(iterator, ep);
 * --------------------------------------
 * This function returns the index at which the element stored
 * at address ep must be inserted.  The answer is the end of the
 * block if the iterator is not sorted, and also if the element
 * is not smaller than the last one; the second test costs one
 * comparison and settles the matter at once for a collection
 * that supplies its elements in increasing order.  In the
 * remaining case a binary search finds the first element that
 * is greater than the new one.  An element therefore always
 * goes after the elements equal to it, which keeps equal
 * elements in the order in which they were added.  The elements
 * that StepIterator has already delivered are left alone.
 */

static int PlaceFor(iteratorADT iterator, void *ep)
{
    int low, high, middle;

    low = iterator->next;
    high = iterator->count;
    if (iterator->order == UnsortedFn || low == high) return (high);
    if (iterator->order(ep, Slot(iterator, high - 1)) >= 0) return (high);
    high--;
    while (low < high) {
        middle = low + (high - low) / 2;
        if (iterator->order(ep, Slot(iterator, middle)) < 0) {
            high = middle;
        } else {
            low = middle + 1;
        }
    }
    return (low);
}
