/*
 * File: ex14.c
 * ------------
 * Chapter 2, programming exercise 14.
 * Data structures for a prototype of a library card catalog, which
 * can hold up to 1000 books, and the procedure SearchBySubject,
 * which lists the books filed under a given subject heading.
 *
 * The test program loads the catalog from the text file books.txt
 * and then answers subject queries typed by the user.  In the file
 * each book takes seven lines:
 *
 *   title
 *   authors, separated by semicolons (at most five)
 *   Library of Congress catalog number
 *   subject headings, separated by semicolons (at most five)
 *   publisher
 *   year of publication
 *   C if the book circulates, N if it does not
 *
 * A blank line may separate one book from the next.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/* Constants */

#define MaxBooks    1000
#define MaxAuthors     5
#define MaxSubjects    5
#define CatalogFile "books.txt"

/*
 * Type: bookT
 * -----------
 * The information kept for one book.  The lists of authors and of
 * subject headings are arrays with an allocated size of five; the
 * fields nAuthors and nSubjects hold their effective sizes.
 */

typedef struct {
    string title;
    string authors[MaxAuthors];
    int nAuthors;
    string catalogNumber;
    string subjects[MaxSubjects];
    int nSubjects;
    string publisher;
    int year;
    bool circulating;
} bookT;

/*
 * Type: libraryT
 * --------------
 * The whole database: an array with room for MaxBooks books and the
 * number of books actually stored in it.  A variable of this type
 * contains the entire catalog (it occupies a good deal of memory,
 * so the test program declares it as a static variable).
 */

typedef struct {
    bookT books[MaxBooks];
    int nBooks;
} libraryT;

/* Private function prototypes */

static void SearchBySubject(libraryT *libdata, string subject);
static void ReadLibrary(libraryT *libdata, string filename);
static string ReadBookLine(FILE *infile);
static int SplitList(string line, string list[], int max);
static string TrimSpaces(string s);
static bool SameHeading(string s1, string s2);

/* Main program */

int main(void)
{
    static libraryT libdata;
    string subject;

    ReadLibrary(&libdata, CatalogFile);
    printf("The catalog contains %d books.\n", libdata.nBooks);
    printf("Enter a blank line to stop.\n");
    while (TRUE) {
        printf("Subject: ");
        subject = GetLine();
        if (StringLength(subject) == 0) break;
        SearchBySubject(&libdata, subject);
    }
    return 0;
}

/*
 * Function: SearchBySubject
 * Usage: SearchBySubject(&libdata, subject);
 * ------------------------------------------
 * Displays the title, the first author and the Library of Congress
 * catalog number of every book that lists subject among its subject
 * headings.  The comparison ignores the case of the letters.  The
 * database is passed by address because copying a structure of this
 * size at every call would be wasteful; the procedure does not
 * change it.
 */

static void SearchBySubject(libraryT *libdata, string subject)
{
    bookT *bp;
    int i, j, nFound;

    nFound = 0;
    for (i = 0; i < libdata->nBooks; i++) {
        bp = &libdata->books[i];
        for (j = 0; j < bp->nSubjects; j++) {
            if (SameHeading(bp->subjects[j], subject)) {
                printf("%s; %s; %s\n", bp->title,
                       (bp->nAuthors > 0) ? bp->authors[0] : "(no author)",
                       bp->catalogNumber);
                nFound++;
                break;
            }
        }
    }
    if (nFound == 0) printf("No books found for that subject.\n");
}

/*
 * Function: ReadLibrary
 * Usage: ReadLibrary(&libdata, filename);
 * ---------------------------------------
 * Fills the database with the books described in the named file,
 * whose format is explained at the beginning of this program.
 */

static void ReadLibrary(libraryT *libdata, string filename)
{
    FILE *infile;
    string line;
    bookT *bp;

    infile = fopen(filename, "r");
    if (infile == NULL) Error("Can't open the file %s", filename);
    libdata->nBooks = 0;
    while (TRUE) {
        do {
            line = ReadLine(infile);
        } while (line != NULL && StringLength(TrimSpaces(line)) == 0);
        if (line == NULL) break;
        if (libdata->nBooks == MaxBooks) Error("Too many books");
        bp = &libdata->books[libdata->nBooks];
        bp->title = TrimSpaces(line);
        bp->nAuthors = SplitList(ReadBookLine(infile), bp->authors,
                                 MaxAuthors);
        bp->catalogNumber = ReadBookLine(infile);
        bp->nSubjects = SplitList(ReadBookLine(infile), bp->subjects,
                                  MaxSubjects);
        bp->publisher = ReadBookLine(infile);
        bp->year = StringToInteger(ReadBookLine(infile));
        line = ConvertToUpperCase(ReadBookLine(infile));
        if (!StringEqual(line, "C") && !StringEqual(line, "N")) {
            Error("The last line for \"%s\" must be C or N", bp->title);
        }
        bp->circulating = StringEqual(line, "C");
        libdata->nBooks++;
    }
    fclose(infile);
}

/*
 * Function: ReadBookLine
 * Usage: line = ReadBookLine(infile);
 * -----------------------------------
 * Reads the next line of a book description, without the blanks at
 * its ends.  Reaching the end of the file here means that the last
 * description is incomplete, which is an error.
 */

static string ReadBookLine(FILE *infile)
{
    string line;

    line = ReadLine(infile);
    if (line == NULL) Error("The last book in the file is incomplete");
    return (TrimSpaces(line));
}

/*
 * Function: SplitList
 * Usage: n = SplitList(line, list, max);
 * --------------------------------------
 * Divides the line at its semicolons, stores the pieces (without
 * surrounding blanks, and skipping empty ones) in the array list
 * and returns how many there are.  More than max pieces is an
 * error.
 */

static int SplitList(string line, string list[], int max)
{
    int n, start, finish;
    string item;

    n = 0;
    start = 0;
    while (start <= StringLength(line)) {
        finish = FindChar(';', line, start);
        if (finish == -1) finish = StringLength(line);
        item = TrimSpaces(SubString(line, start, finish - 1));
        if (StringLength(item) > 0) {
            if (n == max) Error("Too many items in the list \"%s\"", line);
            list[n++] = item;
        }
        start = finish + 1;
    }
    return (n);
}

/*
 * Function: TrimSpaces
 * Usage: t = TrimSpaces(s);
 * -------------------------
 * Returns a copy of s without the white space at its two ends.
 */

static string TrimSpaces(string s)
{
    int first, last;

    first = 0;
    last = StringLength(s) - 1;
    while (first <= last && isspace((unsigned char) s[first])) first++;
    while (last >= first && isspace((unsigned char) s[last])) last--;
    return (SubString(s, first, last));
}

/*
 * Function: SameHeading
 * Usage: if (SameHeading(s1, s2)) . . .
 * -------------------------------------
 * Returns TRUE if the two subject headings are equal apart from the
 * case of their letters and the blanks at their ends.
 */

static bool SameHeading(string s1, string s2)
{
    return (StringEqual(ConvertToLowerCase(TrimSpaces(s1)),
                        ConvertToLowerCase(TrimSpaces(s2))));
}
