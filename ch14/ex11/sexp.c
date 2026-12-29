/*
 * File: sexp.c
 * ------------
 * Exercise 14.11: s-expressions behind the sexp.h interface.
 *
 * As the exercise asks, an s-expression is a pointer to a record
 * made of a type code and a union, with one member of the union
 * for each type that has data.  NIL has no record at all, because
 * it is the NULL pointer.
 *
 * Atoms must be unique, so the package remembers every atom it has
 * created.  The atoms themselves form a binary search tree ordered
 * by name: the two links of the tree are part of the data of an
 * atom, and StringToAtom walks down the tree before it creates
 * anything.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "strlib.h"
#include "sexp.h"

struct sexpCDT {
    sexpTypeT tag;
    union {
        int number;                 /* NumberType */
        struct {                    /* AtomType */
            string name;
            sexpADT before;         /* atoms with a smaller name */
            sexpADT after;          /* atoms with a larger name */
        } atom;
        struct {                    /* DtprType */
            sexpADT first;
            sexpADT rest;
        } pair;
    } as;
};

/*
 * Private variable: allAtoms
 * --------------------------
 * The root of the tree of all the atoms created so far.
 */

static sexpADT allAtoms = NIL;

/* Private function prototypes */

static sexpADT NewRecord(sexpTypeT tag);
static sexpADT Expect(sexpADT sx, sexpTypeT tag, string complaint);

/* Exported entries */

sexpTypeT SexpType(sexpADT sx)
{
    return ((sx == NIL) ? NilType : sx->tag);
}

sexpADT Car(sexpADT sx)
{
    return (Expect(sx, DtprType, "Car: dotted pair required")->as.pair.first);
}

sexpADT Cdr(sexpADT sx)
{
    return (Expect(sx, DtprType, "Cdr: dotted pair required")->as.pair.rest);
}

sexpADT Cons(sexpADT car, sexpADT cdr)
{
    sexpADT sx;

    sx = NewRecord(DtprType);
    sx->as.pair.first = car;
    sx->as.pair.rest = cdr;
    return (sx);
}

/*
 * Implementation notes: StringToAtom
 * ----------------------------------
 * The variable place always points to the link of the tree that
 * would lead to the atom called name.  The loop follows the links
 * until it finds the atom or an empty link; in the second case the
 * atom does not exist yet, and the new one is hung on that link.
 */

sexpADT StringToAtom(string name)
{
    sexpADT *place, atom;
    int order;

    place = &allAtoms;
    while ((atom = *place) != NIL) {
        order = strcmp(name, atom->as.atom.name);
        if (order == 0) return (atom);
        place = (order < 0) ? &atom->as.atom.before : &atom->as.atom.after;
    }
    atom = NewRecord(AtomType);
    atom->as.atom.name = CopyString(name);
    atom->as.atom.before = atom->as.atom.after = NIL;
    *place = atom;
    return (atom);
}

string AtomToString(sexpADT atom)
{
    return (Expect(atom, AtomType, "AtomToString: atom required")->as.atom.name);
}

sexpADT NumberToSexp(int n)
{
    sexpADT sx;

    sx = NewRecord(NumberType);
    sx->as.number = n;
    return (sx);
}

int SexpToNumber(sexpADT sx)
{
    return (Expect(sx, NumberType, "SexpToNumber: number required")->as.number);
}

/* Private functions */

/*
 * Function: NewRecord
 * Usage: sx = NewRecord(tag);
 * ---------------------------
 * This function allocates the record of an s-expression of the
 * given type.  The caller fills in the data.
 */

static sexpADT NewRecord(sexpTypeT tag)
{
    sexpADT sx;

    sx = New(sexpADT);
    sx->tag = tag;
    return (sx);
}

/*
 * Function: Expect
 * Usage: sx = Expect(sx, tag, complaint);
 * ---------------------------------------
 * This function returns sx itself if it has the given type and
 * otherwise calls Error with the message complaint.
 */

static sexpADT Expect(sexpADT sx, sexpTypeT tag, string complaint)
{
    if (SexpType(sx) != tag) Error(complaint);
    return (sx);
}
