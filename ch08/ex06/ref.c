/*
 * File: ref.c
 * -----------
 * Chapter 8, programming exercise 6.
 *
 * Implementation of the ref.h interface.  All the functions have
 * the same structure, which differs only in the type involved.
 */

#include <stdio.h>
#include "genlib.h"
#include "ref.h"

/* Private function prototypes */

static void CheckRef(void *ref);

/* Part 1 -- Functions to create pointers from basic types */

void *NewRefInt(int value)
{
    int *ptr;

    ptr = New(int *);
    *ptr = value;
    return (ptr);
}

void *NewRefShort(short value)
{
    short *ptr;

    ptr = New(short *);
    *ptr = value;
    return (ptr);
}

void *NewRefLong(long value)
{
    long *ptr;

    ptr = New(long *);
    *ptr = value;
    return (ptr);
}

void *NewRefFloat(float value)
{
    float *ptr;

    ptr = New(float *);
    *ptr = value;
    return (ptr);
}

void *NewRefDouble(double value)
{
    double *ptr;

    ptr = New(double *);
    *ptr = value;
    return (ptr);
}

void *NewRefChar(char value)
{
    char *ptr;

    ptr = New(char *);
    *ptr = value;
    return (ptr);
}

void *NewRefBool(bool value)
{
    bool *ptr;

    ptr = New(bool *);
    *ptr = value;
    return (ptr);
}

void *NewRefUnsigned(unsigned value)
{
    unsigned *ptr;

    ptr = New(unsigned *);
    *ptr = value;
    return (ptr);
}

void *NewRefUnsignedShort(unsigned short value)
{
    unsigned short *ptr;

    ptr = New(unsigned short *);
    *ptr = value;
    return (ptr);
}

void *NewRefUnsignedLong(unsigned long value)
{
    unsigned long *ptr;

    ptr = New(unsigned long *);
    *ptr = value;
    return (ptr);
}

void *NewRefUnsignedChar(unsigned char value)
{
    unsigned char *ptr;

    ptr = New(unsigned char *);
    *ptr = value;
    return (ptr);
}

/* Part 2 -- Functions to dereference generic pointers */

int RefToInt(void *ref)
{
    CheckRef(ref);
    return (*((int *) ref));
}

short RefToShort(void *ref)
{
    CheckRef(ref);
    return (*((short *) ref));
}

long RefToLong(void *ref)
{
    CheckRef(ref);
    return (*((long *) ref));
}

float RefToFloat(void *ref)
{
    CheckRef(ref);
    return (*((float *) ref));
}

double RefToDouble(void *ref)
{
    CheckRef(ref);
    return (*((double *) ref));
}

char RefToChar(void *ref)
{
    CheckRef(ref);
    return (*((char *) ref));
}

bool RefToBool(void *ref)
{
    CheckRef(ref);
    return (*((bool *) ref));
}

unsigned RefToUnsigned(void *ref)
{
    CheckRef(ref);
    return (*((unsigned *) ref));
}

unsigned short RefToUnsignedShort(void *ref)
{
    CheckRef(ref);
    return (*((unsigned short *) ref));
}

unsigned long RefToUnsignedLong(void *ref)
{
    CheckRef(ref);
    return (*((unsigned long *) ref));
}

unsigned char RefToUnsignedChar(void *ref)
{
    CheckRef(ref);
    return (*((unsigned char *) ref));
}

/* Private functions */

/*
 * Function: CheckRef
 * Usage: CheckRef(ref);
 * ---------------------
 * Calls Error if ref is NULL, which cannot be dereferenced.
 */

static void CheckRef(void *ref)
{
    if (ref == NULL) Error("Attempt to dereference a NULL reference");
}
