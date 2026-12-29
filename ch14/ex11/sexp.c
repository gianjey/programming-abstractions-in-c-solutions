/*
 * File: sexp.c
 * ------------
 * Exercise 14.11: this file implements the sexp.h interface.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "sexp.h"

/*
 * Constants
 * ---------
 * NBuckets   -- Number of buckets in the table of atoms
 * Multiplier -- Multiplier used by the hash function
 */

#define NBuckets 211
#define Multiplier 31

/*
 * Type: sexpCDT
 * -------------
 * An s-expression is a tagged union, like the expression nodes of
 * the chapter: the type field tells which member of value is in
 * use.  NIL has no record at all, because it is the NULL pointer.
 * The link field is used only by atoms: it chains the atoms that
 * fall in the same bucket of the atom table.
 */

struct sexpCDT {
    sexpTypeT type;
    union {
        int numberRep;
        struct {
            string name;
            sexpADT link;
        } atomRep;
        struct {
            sexpADT car;
            sexpADT cdr;
        } dtprRep;
    } value;
};

/*
 * Private variable: atomTable
 * ---------------------------
 * Hash table of all the atoms created so far.  StringToAtom looks
 * here first, which is what makes atoms unique.  Being static, the
 * buckets start out as NULL.
 */

static sexpADT atomTable[NBuckets];

/* Private function prototypes */

static int Hash(string s);

/* Exported entries */

sexpTypeT SexpType(sexpADT sx)
{
    if (sx == NIL) return (NilType);
    return (sx->type);
}

sexpADT Car(sexpADT sx)
{
    if (SexpType(sx) != DtprType) Error("Car: dotted pair required");
    return (sx->value.dtprRep.car);
}

sexpADT Cdr(sexpADT sx)
{
    if (SexpType(sx) != DtprType) Error("Cdr: dotted pair required");
    return (sx->value.dtprRep.cdr);
}

sexpADT Cons(sexpADT car, sexpADT cdr)
{
    sexpADT sx;

    sx = New(sexpADT);
    sx->type = DtprType;
    sx->value.dtprRep.car = car;
    sx->value.dtprRep.cdr = cdr;
    return (sx);
}

sexpADT StringToAtom(string name)
{
    sexpADT sx;
    int bucket;

    bucket = Hash(name);
    for (sx = atomTable[bucket]; sx != NULL; sx = sx->value.atomRep.link) {
        if (StringEqual(sx->value.atomRep.name, name)) return (sx);
    }
    sx = New(sexpADT);
    sx->type = AtomType;
    sx->value.atomRep.name = CopyString(name);
    sx->value.atomRep.link = atomTable[bucket];
    atomTable[bucket] = sx;
    return (sx);
}

string AtomToString(sexpADT atom)
{
    if (SexpType(atom) != AtomType) Error("AtomToString: atom required");
    return (atom->value.atomRep.name);
}

sexpADT NumberToSexp(int n)
{
    sexpADT sx;

    sx = New(sexpADT);
    sx->type = NumberType;
    sx->value.numberRep = n;
    return (sx);
}

int SexpToNumber(sexpADT sx)
{
    if (SexpType(sx) != NumberType) Error("SexpToNumber: number required");
    return (sx->value.numberRep);
}

/* Private functions */

/*
 * Function: Hash
 * Usage: bucket = Hash(s);
 * ------------------------
 * This function maps the string s to a bucket of the atom table.
 */

static int Hash(string s)
{
    unsigned long hashcode;
    int i;

    hashcode = 0;
    for (i = 0; s[i] != '\0'; i++) {
        hashcode = hashcode * Multiplier + (unsigned char) s[i];
    }
    return ((int) (hashcode % NBuckets));
}
