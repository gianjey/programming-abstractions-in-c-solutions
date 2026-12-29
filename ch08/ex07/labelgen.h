/*
 * File: labelgen.h
 * ----------------
 * Chapter 8, programming exercise 7.
 *
 * Interface to a label generator: an abstraction that produces a
 * sequence of names made of a fixed prefix followed by a number
 * that grows by one at each request, such as "Figure 1",
 * "Figure 2", "Figure 3".  The generator is an abstract type, so a
 * client can keep any number of independent sequences active at
 * the same time.
 */

#ifndef _labelgen_h
#define _labelgen_h

#include "genlib.h"

/*
 * Type: labelGeneratorADT
 * -----------------------
 * The abstract type of a label generator.  Its representation is
 * private to labelgen.c.
 */

typedef struct labelGeneratorCDT *labelGeneratorADT;

/*
 * Function: NewLabelGenerator
 * Usage: generator = NewLabelGenerator(prefix, index);
 * ----------------------------------------------------
 * Creates a generator whose labels consist of prefix followed by
 * the numbers index, index + 1, index + 2 and so on.  The
 * generator keeps its own copy of the prefix.
 */

labelGeneratorADT NewLabelGenerator(string prefix, int index);

/*
 * Function: FreeLabelGenerator
 * Usage: FreeLabelGenerator(generator);
 * -------------------------------------
 * Frees the storage of the generator.  Labels already returned
 * belong to the client and remain valid.
 */

void FreeLabelGenerator(labelGeneratorADT generator);

/*
 * Function: GetNextLabel
 * Usage: label = GetNextLabel(generator);
 * ---------------------------------------
 * Returns the next label of the sequence as a newly allocated
 * string and advances the generator.
 */

string GetNextLabel(labelGeneratorADT generator);

#endif
