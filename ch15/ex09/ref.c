/*
 * File: ref.c
 * -----------
 * Chapter 15, exercise 9.
 * This file implements the ref.h interface in such a way that
 * the type of a reference is checked when the reference is
 * used.  A pointer returned by one of the NewRef functions
 * points to a block with three parts:
 *
 *     +--------------------+
 *     | value (a union)    |  <-- the pointer given to the client
 *     +--------------------+
 *     | password           |
 *     +--------------------+
 *     | type code          |
 *     +--------------------+
 *
 * The password is a fixed pattern of bits that identifies the
 * blocks created here, in the same way as the password of the
 * iterator package in this chapter.  The type code says which
 * member of the union is in use.  Each RefTo function checks
 * both before it returns the value, and calls Error if the
 * pointer was not created by this package or was created for a
 * value of a different type.
 *
 * The password cannot make the check infallible.  To test it,
 * the package has to read the memory that follows the address
 * it is given; if that address is not a reference, those bytes
 * belong to something else, and nothing prevents them from
 * containing the password by chance (or from lying outside the
 * memory of the program).  The check catches the common
 * mistakes, not every possible one.
 */

#include <stdio.h>
#include "genlib.h"
#include "ref.h"

/*
 * Constant: RefPassword
 * ---------------------
 * This is the bit pattern stored in every reference block.
 */

#define RefPassword 2718281828UL

/*
 * Type: typeCodeT
 * ---------------
 * This type assigns a numeric code to each of the atomic types
 * supported by the interface.  The codes are also the indices
 * of the array typeNames.
 */

typedef enum {
    IntTypeCode,
    ShortTypeCode,
    LongTypeCode,
    FloatTypeCode,
    DoubleTypeCode,
    CharTypeCode,
    BoolTypeCode,
    UnsignedTypeCode,
    UnsignedShortTypeCode,
    UnsignedLongTypeCode,
    UnsignedCharTypeCode,
    NTypeCodes
} typeCodeT;

static string typeNames[NTypeCodes] = {
    "int", "short", "long", "float", "double", "char", "bool",
    "unsigned", "unsigned short", "unsigned long", "unsigned char"
};

/*
 * Type: atomT
 * -----------
 * This union is large enough to hold a value of any of the
 * atomic types.
 */

typedef union {
    int intRep;
    short shortRep;
    long longRep;
    float floatRep;
    double doubleRep;
    char charRep;
    bool boolRep;
    unsigned unsignedRep;
    unsigned short unsignedShortRep;
    unsigned long unsignedLongRep;
    unsigned char unsignedCharRep;
} atomT;

/*
 * Type: refBlockT
 * ---------------
 * This is the block to which a reference points.  The value is
 * the first field, so the address of the block is also the
 * address of the value.
 */

typedef struct {
    atomT value;
    unsigned long password;
    typeCodeT typeCode;
} refBlockT;

/* Private function prototypes */

static refBlockT *NewRefBlock(typeCodeT typeCode);
static refBlockT *CheckRef(void *ref, typeCodeT typeCode, string fnName);

/* Part 1 -- Functions that create a pointer from a value */

void *NewRefInt(int value)
{
    refBlockT *bp = NewRefBlock(IntTypeCode);

    bp->value.intRep = value;
    return (bp);
}

void *NewRefShort(short value)
{
    refBlockT *bp = NewRefBlock(ShortTypeCode);

    bp->value.shortRep = value;
    return (bp);
}

void *NewRefLong(long value)
{
    refBlockT *bp = NewRefBlock(LongTypeCode);

    bp->value.longRep = value;
    return (bp);
}

void *NewRefFloat(float value)
{
    refBlockT *bp = NewRefBlock(FloatTypeCode);

    bp->value.floatRep = value;
    return (bp);
}

void *NewRefDouble(double value)
{
    refBlockT *bp = NewRefBlock(DoubleTypeCode);

    bp->value.doubleRep = value;
    return (bp);
}

void *NewRefChar(char value)
{
    refBlockT *bp = NewRefBlock(CharTypeCode);

    bp->value.charRep = value;
    return (bp);
}

void *NewRefBool(bool value)
{
    refBlockT *bp = NewRefBlock(BoolTypeCode);

    bp->value.boolRep = value;
    return (bp);
}

void *NewRefUnsigned(unsigned value)
{
    refBlockT *bp = NewRefBlock(UnsignedTypeCode);

    bp->value.unsignedRep = value;
    return (bp);
}

void *NewRefUnsignedShort(unsigned short value)
{
    refBlockT *bp = NewRefBlock(UnsignedShortTypeCode);

    bp->value.unsignedShortRep = value;
    return (bp);
}

void *NewRefUnsignedLong(unsigned long value)
{
    refBlockT *bp = NewRefBlock(UnsignedLongTypeCode);

    bp->value.unsignedLongRep = value;
    return (bp);
}

void *NewRefUnsignedChar(unsigned char value)
{
    refBlockT *bp = NewRefBlock(UnsignedCharTypeCode);

    bp->value.unsignedCharRep = value;
    return (bp);
}

/* Part 2 -- Functions that return the value behind a pointer */

int RefToInt(void *ref)
{
    return (CheckRef(ref, IntTypeCode, "RefToInt")->value.intRep);
}

short RefToShort(void *ref)
{
    return (CheckRef(ref, ShortTypeCode, "RefToShort")->value.shortRep);
}

long RefToLong(void *ref)
{
    return (CheckRef(ref, LongTypeCode, "RefToLong")->value.longRep);
}

float RefToFloat(void *ref)
{
    return (CheckRef(ref, FloatTypeCode, "RefToFloat")->value.floatRep);
}

double RefToDouble(void *ref)
{
    return (CheckRef(ref, DoubleTypeCode, "RefToDouble")->value.doubleRep);
}

char RefToChar(void *ref)
{
    return (CheckRef(ref, CharTypeCode, "RefToChar")->value.charRep);
}

bool RefToBool(void *ref)
{
    return (CheckRef(ref, BoolTypeCode, "RefToBool")->value.boolRep);
}

unsigned RefToUnsigned(void *ref)
{
    return (CheckRef(ref, UnsignedTypeCode,
                     "RefToUnsigned")->value.unsignedRep);
}

unsigned short RefToUnsignedShort(void *ref)
{
    return (CheckRef(ref, UnsignedShortTypeCode,
                     "RefToUnsignedShort")->value.unsignedShortRep);
}

unsigned long RefToUnsignedLong(void *ref)
{
    return (CheckRef(ref, UnsignedLongTypeCode,
                     "RefToUnsignedLong")->value.unsignedLongRep);
}

unsigned char RefToUnsignedChar(void *ref)
{
    return (CheckRef(ref, UnsignedCharTypeCode,
                     "RefToUnsignedChar")->value.unsignedCharRep);
}

/* Private functions */

/*
 * Function: NewRefBlock
 * Usage: bp = NewRefBlock(typeCode);
 * ----------------------------------
 * This function allocates a reference block and fills in its
 * password and type code.  The caller stores the value.
 */

static refBlockT *NewRefBlock(typeCodeT typeCode)
{
    refBlockT *bp;

    bp = New(refBlockT *);
    bp->password = RefPassword;
    bp->typeCode = typeCode;
    return (bp);
}

/*
 * Function: CheckRef
 * Usage: bp = CheckRef(ref, typeCode, "RefToInt");
 * ------------------------------------------------
 * This function makes the run-time checks for the function
 * whose name is fnName.  It reports an error if ref is NULL, if
 * the block does not contain the password, or if its type code
 * is not the expected one.  Otherwise it returns ref as a
 * pointer to a reference block.
 */

static refBlockT *CheckRef(void *ref, typeCodeT typeCode, string fnName)
{
    refBlockT *bp;

    bp = ref;
    if (bp == NULL) {
        Error("%s: The reference is NULL", fnName);
    }
    if (bp->password != RefPassword) {
        Error("%s: The pointer was not created by the ref package", fnName);
    }
    if (bp->typeCode != typeCode) {
        if (bp->typeCode < 0 || bp->typeCode >= NTypeCodes) {
            Error("%s: The reference is damaged", fnName);
        }
        Error("%s: The reference points to a value of type %s, not %s",
              fnName, typeNames[bp->typeCode], typeNames[typeCode]);
    }
    return (bp);
}
