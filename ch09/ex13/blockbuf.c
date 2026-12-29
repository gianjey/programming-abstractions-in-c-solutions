/*
 * File: blockbuf.c
 * ----------------
 * Chapter 9, exercise 13.  Implementation of the buffer.h
 * interface as a doubly linked list of blocks, each of which
 * holds up to MaxCharsPerBlock characters.  The pointers are
 * then shared by several characters, and an insertion or a
 * deletion never moves more than MaxCharsPerBlock characters,
 * so every editing operation still runs in constant time.
 *
 * Design decisions
 * ----------------
 * 1. The blocks form a linear doubly linked list without dummy
 *    block.  The prev field of the first block and the next
 *    field of the last block are NULL.  The buffer structure
 *    keeps a pointer to both ends, so that the jumps to the
 *    start and to the end take constant time.
 *
 * 2. There is always at least one block.  The empty buffer
 *    consists of a single block whose count is 0.  That is the
 *    only situation in which a block may be empty: as soon as a
 *    deletion empties a block that is not the only one, the
 *    block is unlinked and freed.
 *
 * 3. The cursor is the pair (block, index), where index is the
 *    number of characters of that block that precede the cursor
 *    (0 <= index <= block->count).  A cursor that falls between
 *    two blocks could be described in two ways (after the last
 *    character of one or before the first of the other), so the
 *    representation is made unique by this rule: the cursor
 *    always belongs to the block of the character that precedes
 *    it.  Therefore index is at least 1, with one exception: at
 *    the beginning of the buffer the cursor is (first, 0).
 *    The cursor is at the end of the buffer when block is the
 *    last one and index equals its count.
 *
 * 4. A character inserted into a full block splits the block in
 *    two halves first; the new block is linked right after the
 *    old one and receives the second half of the characters.
 */

#include <stdio.h>
#include "genlib.h"
#include "buffer.h"

/*
 * Constant: MaxCharsPerBlock
 * --------------------------
 * Capacity of a block.  It can be set on the compiler command
 * line (-DMaxCharsPerBlock=4 reproduces the pictures of the
 * book).  It must be at least 2, otherwise a block could not be
 * split into two non-empty halves.
 */

#ifndef MaxCharsPerBlock
#define MaxCharsPerBlock 64
#endif

#if MaxCharsPerBlock < 2
#error MaxCharsPerBlock must be at least 2
#endif

/*
 * Type: blockT
 * ------------
 * A block holds the links to its neighbors, the number of
 * characters it contains and the characters themselves, which
 * occupy the elements 0 .. count-1 of the array.
 */

typedef struct blockT {
    struct blockT *prev;
    struct blockT *next;
    int count;
    char chars[MaxCharsPerBlock];
} blockT;

/*
 * Type: bufferCDT
 * ---------------
 * first and last point to the two ends of the list of blocks;
 * block and index give the cursor position as explained in the
 * design decisions at the beginning of this file.
 */

struct bufferCDT {
    blockT *first;
    blockT *last;
    blockT *block;
    int index;
};

/* Private function prototypes */

static blockT *NewBlock(void);
static void SplitBlock(bufferADT buffer, blockT *bp);
static void RemoveBlock(bufferADT buffer, blockT *bp);

/* Exported entries */

bufferADT NewBuffer(void)
{
    bufferADT buffer;

    buffer = New(bufferADT);
    buffer->first = buffer->last = buffer->block = NewBlock();
    buffer->index = 0;
    return (buffer);
}

/*
 * Implementation notes: FreeBuffer
 * --------------------------------
 * The next pointer of a block is saved before the block is
 * freed, so the loop never reads memory already returned to the
 * heap.  Every block is reachable from first through the next
 * links, so the loop frees them all.
 */

void FreeBuffer(bufferADT buffer)
{
    blockT *bp, *next;

    bp = buffer->first;
    while (bp != NULL) {
        next = bp->next;
        FreeBlock(bp);
        bp = next;
    }
    FreeBlock(buffer);
}

/*
 * Implementation notes: MoveCursorForward, MoveCursorBackward
 * -----------------------------------------------------------
 * Inside a block the motion only changes the index.  Moving
 * forward from the end of a block passes the first character of
 * the next block, which gives index 1 there.  Moving backward
 * over the first character of a block leaves the cursor after
 * the last character of the previous block or, if there is no
 * previous block, at the beginning of the buffer (index 0).
 */

void MoveCursorForward(bufferADT buffer)
{
    if (buffer->index < buffer->block->count) {
        buffer->index++;
    } else if (buffer->block->next != NULL) {
        buffer->block = buffer->block->next;
        buffer->index = 1;
    }
}

void MoveCursorBackward(bufferADT buffer)
{
    if (buffer->index > 1) {
        buffer->index--;
    } else if (buffer->index == 1) {
        if (buffer->block->prev == NULL) {
            buffer->index = 0;
        } else {
            buffer->block = buffer->block->prev;
            buffer->index = buffer->block->count;
        }
    }
}

void MoveCursorToStart(bufferADT buffer)
{
    buffer->block = buffer->first;
    buffer->index = 0;
}

void MoveCursorToEnd(bufferADT buffer)
{
    buffer->block = buffer->last;
    buffer->index = buffer->last->count;
}

/*
 * Implementation notes: InsertCharacter
 * -------------------------------------
 * The new character goes into the cursor block at position
 * index.  If the block is full it is split first; after the
 * split the cursor may have to move to the new block, which
 * happens when it lies beyond the characters left in the old
 * one.  The characters after the cursor are then shifted by one
 * position; at most MaxCharsPerBlock - 1 characters move.
 */

void InsertCharacter(bufferADT buffer, char ch)
{
    blockT *bp;
    int i;

    bp = buffer->block;
    if (bp->count == MaxCharsPerBlock) {
        SplitBlock(buffer, bp);
        if (buffer->index > bp->count) {
            buffer->index -= bp->count;
            bp = buffer->block = bp->next;
        }
    }
    for (i = bp->count; i > buffer->index; i--) {
        bp->chars[i] = bp->chars[i - 1];
    }
    bp->chars[buffer->index] = ch;
    bp->count++;
    buffer->index++;
}

/*
 * Implementation notes: DeleteCharacter
 * -------------------------------------
 * The character after the cursor is either in the cursor block,
 * at position index, or, when the cursor is at the end of its
 * block, at position 0 of the next block.  Once the character
 * has been removed, a block left empty is released unless it is
 * the only one.  The cursor block itself can become empty only
 * when the cursor is at the beginning of the buffer; the cursor
 * is then moved to the block that becomes the first one.
 */

void DeleteCharacter(bufferADT buffer)
{
    blockT *bp;
    int i, pos;

    bp = buffer->block;
    pos = buffer->index;
    if (pos == bp->count) {
        bp = bp->next;
        pos = 0;
        if (bp == NULL) return;
    }
    for (i = pos + 1; i < bp->count; i++) {
        bp->chars[i - 1] = bp->chars[i];
    }
    bp->count--;
    if (bp->count == 0 && buffer->first != buffer->last) {
        if (bp == buffer->block) {
            buffer->block = bp->next;
            buffer->index = 0;
        }
        RemoveBlock(buffer, bp);
    }
}

void DisplayBuffer(bufferADT buffer)
{
    blockT *bp;
    int i;

    for (bp = buffer->first; bp != NULL; bp = bp->next) {
        for (i = 0; i < bp->count; i++) {
            printf(" %c", bp->chars[i]);
        }
    }
    printf("\n");
    for (bp = buffer->first; bp != buffer->block; bp = bp->next) {
        for (i = 0; i < bp->count; i++) {
            printf("  ");
        }
    }
    for (i = 0; i < buffer->index; i++) {
        printf("  ");
    }
    printf("^\n");
}

/* Private functions */

/*
 * Function: NewBlock
 * Usage: bp = NewBlock();
 * -----------------------
 * Allocates an empty block that is not linked to any other.
 */

static blockT *NewBlock(void)
{
    blockT *bp;

    bp = New(blockT *);
    bp->prev = bp->next = NULL;
    bp->count = 0;
    return (bp);
}

/*
 * Function: SplitBlock
 * Usage: SplitBlock(buffer, bp);
 * ------------------------------
 * Divides the block bp in two.  The first half of the characters
 * (the larger half if the count is odd) stays in bp; the rest is
 * moved to a new block linked immediately after bp.  The cursor
 * fields of the buffer are not changed: the caller adjusts them.
 */

static void SplitBlock(bufferADT buffer, blockT *bp)
{
    blockT *np;
    int i, keep;

    keep = (bp->count + 1) / 2;
    np = NewBlock();
    for (i = keep; i < bp->count; i++) {
        np->chars[i - keep] = bp->chars[i];
    }
    np->count = bp->count - keep;
    bp->count = keep;
    np->prev = bp;
    np->next = bp->next;
    if (bp->next == NULL) {
        buffer->last = np;
    } else {
        bp->next->prev = np;
    }
    bp->next = np;
}

/*
 * Function: RemoveBlock
 * Usage: RemoveBlock(buffer, bp);
 * -------------------------------
 * Unlinks the block bp from the list, updating the first and
 * last pointers of the buffer if bp is at one end, and frees it.
 * The caller guarantees that bp is not the only block and that
 * the cursor does not refer to it any longer.
 */

static void RemoveBlock(bufferADT buffer, blockT *bp)
{
    if (bp->prev == NULL) {
        buffer->first = bp->next;
    } else {
        bp->prev->next = bp->next;
    }
    if (bp->next == NULL) {
        buffer->last = bp->prev;
    } else {
        bp->next->prev = bp->prev;
    }
    FreeBlock(bp);
}
