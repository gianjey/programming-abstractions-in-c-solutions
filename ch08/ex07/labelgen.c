/*
 * File: labelgen.c
 * ----------------
 * Chapter 8, programming exercise 7.
 *
 * Implementation of the labelgen.h interface.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "labelgen.h"

/*
 * Type: labelGeneratorCDT
 * -----------------------
 * Concrete representation of a label generator: a private copy of
 * the prefix and the number to use in the next label.
 */

struct labelGeneratorCDT {
    string prefix;
    int nextIndex;
};

/* Exported entries */

labelGeneratorADT NewLabelGenerator(string prefix, int index)
{
    labelGeneratorADT generator;

    if (prefix == NULL) Error("NewLabelGenerator: NULL prefix");
    generator = New(labelGeneratorADT);
    generator->prefix = CopyString(prefix);
    generator->nextIndex = index;
    return (generator);
}

void FreeLabelGenerator(labelGeneratorADT generator)
{
    FreeBlock(generator->prefix);
    FreeBlock(generator);
}

string GetNextLabel(labelGeneratorADT generator)
{
    string number, label;

    number = IntegerToString(generator->nextIndex++);
    label = Concat(generator->prefix, number);
    FreeBlock(number);
    return (label);
}
