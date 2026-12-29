/*
 * File: iterator.c
 * ----------------
 * Implementation of the iterator.h, itertype.h and foreach.h
 * interfaces, written for this repository.  The elements of an
 * iterator are kept in a dynamic array of bytes, each element
 * occupying elementSize bytes.  When a comparison function is
 * supplied, AddToIteratorList keeps the array sorted by inserting
 * each element at its proper position.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "cmpfn.h"
#include "iterator.h"
#include "itertype.h"
#include "foreach.h"

/*
 * Constants
 * ---------
 * IteratorPassword -- Value stored in the header of collection types
 * InitialCapacity  -- Initial number of elements in an iterator
 */

#define IteratorPassword 2718281828UL
#define InitialCapacity 16

/*
 * Type: iteratorCDT
 * -----------------
 * The array data holds count elements of elementSize bytes; next is
 * the index of the element returned by the next StepIterator call.
 */

struct iteratorCDT {
    int elementSize;
    cmpFnT cmpFn;
    char *data;
    int count, capacity, next;
};

/* Exported entries */

iteratorADT NewIterator(void *collection)
{
    iteratorHeaderT *header = collection;

    if (header == NULL || header->password != IteratorPassword) {
        Error("NewIterator: the argument is not a collection type");
    }
    return (header->newFn(collection));
}

bool StepIterator(iteratorADT iterator, void *ep)
{
    if (iterator->next >= iterator->count) return (FALSE);
    memcpy(ep, iterator->data + iterator->next * iterator->elementSize,
           iterator->elementSize);
    iterator->next++;
    return (TRUE);
}

void FreeIterator(iteratorADT iterator)
{
    FreeBlock(iterator->data);
    FreeBlock(iterator);
}

bool StepForEach(iteratorADT iterator, void *ep)
{
    if (StepIterator(iterator, ep)) return (TRUE);
    FreeIterator(iterator);
    return (FALSE);
}

void EnableIteration(void *collection, newIteratorFnT newFn)
{
    iteratorHeaderT *header = collection;

    header->newFn = newFn;
    header->password = IteratorPassword;
}

iteratorADT NewIteratorList(int size, cmpFnT cmpFn)
{
    iteratorADT iterator;

    iterator = New(iteratorADT);
    iterator->elementSize = size;
    iterator->cmpFn = cmpFn;
    iterator->capacity = InitialCapacity;
    iterator->data = GetBlock(iterator->capacity * size);
    iterator->count = iterator->next = 0;
    return (iterator);
}

/*
 * Implementation notes: AddToIteratorList
 * ---------------------------------------
 * The array is doubled when it is full.  For a sorted iterator the
 * function walks backward from the end, which makes the common case
 * of elements arriving in order a constant-time operation.
 */

void AddToIteratorList(iteratorADT iterator, void *ep)
{
    char *newData;
    int pos, size;

    size = iterator->elementSize;
    if (iterator->count == iterator->capacity) {
        iterator->capacity *= 2;
        newData = GetBlock(iterator->capacity * size);
        memcpy(newData, iterator->data, iterator->count * size);
        FreeBlock(iterator->data);
        iterator->data = newData;
    }
    pos = iterator->count;
    if (iterator->cmpFn != UnsortedFn) {
        while (pos > iterator->next
               && iterator->cmpFn(ep, iterator->data + (pos - 1) * size) < 0) {
            pos--;
        }
        memmove(iterator->data + (pos + 1) * size,
                iterator->data + pos * size,
                (iterator->count - pos) * size);
    }
    memcpy(iterator->data + pos * size, ep, size);
    iterator->count++;
}
