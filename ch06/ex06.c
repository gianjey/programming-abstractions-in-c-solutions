/*
 * File: ex06.c
 * ------------
 * Chapter 6, exercise 6.  This program simulates the paint-bucket
 * tool of a drawing program on a monochrome screen.  It reads a
 * picture from a text file, shows it, and then repeatedly asks
 * for the coordinates of a pixel and paints black that pixel and
 * every white pixel connected to it by a chain of white pixels.
 * Two pixels are connected when they are next to each other
 * horizontally or vertically.
 *
 * In the picture file each line is a row of pixels, '#' for a
 * black pixel and '.' (or a space) for a white one.  The default
 * file house.txt contains a house like the one in the book.
 * Coordinates are entered as column and row, both counted from 0
 * starting at the upper left corner; a negative column ends the
 * program.
 *
 * The screen is represented by the functions the exercise takes
 * for granted (GetPixelState, SetPixelState, OutsidePixelBounds),
 * implemented here on top of a private array.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "simpio.h"

#define DefaultPictureFile "house.txt"

/*
 * Constants: MaxRows, MaxCols
 * ---------------------------
 * The size of the largest picture the program can hold.
 */

#define MaxRows 60
#define MaxCols 78

/* Types */

typedef struct {
    int x, y;
} pointT;

typedef enum { White, Black } pixelStateT;

/*
 * Private variables
 * -----------------
 * The pixel array and its dimensions.  pixels[y][x] is the pixel
 * in column x of row y; row 0 is the top row.
 */

static pixelStateT pixels[MaxRows][MaxCols];
static int nRows, nCols;

/* Private function prototypes */

static void FillRegion(pointT pt);
static pixelStateT GetPixelState(pointT pt);
static void SetPixelState(pointT pt, pixelStateT state);
static bool OutsidePixelBounds(pointT pt);
static void ReadPicture(string filename);
static void DisplayPicture(void);

/* Main program */

int main(void)
{
    string filename;
    pointT pt;

    printf("Picture file [%s]: ", DefaultPictureFile);
    filename = GetLine();
    if (filename[0] == '\0') filename = DefaultPictureFile;
    ReadPicture(filename);
    printf("The picture is %d pixels wide and %d pixels high.\n",
           nCols, nRows);
    DisplayPicture();
    while (TRUE) {
        printf("Column of the pixel to fill from (negative to stop): ");
        pt.x = GetInteger();
        if (pt.x < 0) break;
        printf("Row of the pixel to fill from: ");
        pt.y = GetInteger();
        if (OutsidePixelBounds(pt)) {
            printf("That pixel is not on the screen.\n");
        } else if (GetPixelState(pt) == Black) {
            printf("That pixel is already black; nothing changes.\n");
        } else {
            FillRegion(pt);
            DisplayPicture();
        }
    }
    return (0);
}

/*
 * Function: FillRegion
 * Usage: FillRegion(pt);
 * ----------------------
 * Paints black the white region that contains pt.  A point off
 * the screen and a pixel that is already black are the simple
 * cases, for which there is nothing to do.  Otherwise the pixel
 * is painted and the fill continues from its four neighbors.
 * Painting the pixel before the recursive calls is what makes the
 * recursion stop: a painted pixel is never entered again.
 */

static void FillRegion(pointT pt)
{
    pointT next;

    if (OutsidePixelBounds(pt)) return;
    if (GetPixelState(pt) == Black) return;
    SetPixelState(pt, Black);
    next = pt; next.y--; FillRegion(next);
    next = pt; next.x++; FillRegion(next);
    next = pt; next.y++; FillRegion(next);
    next = pt; next.x--; FillRegion(next);
}

/*
 * Function: GetPixelState
 * Usage: state = GetPixelState(pt);
 * ---------------------------------
 * Returns the color of the pixel at pt, which must be on the
 * screen.
 */

static pixelStateT GetPixelState(pointT pt)
{
    if (OutsidePixelBounds(pt)) Error("GetPixelState: pixel off screen");
    return (pixels[pt.y][pt.x]);
}

/*
 * Function: SetPixelState
 * Usage: SetPixelState(pt, state);
 * --------------------------------
 * Changes the color of the pixel at pt, which must be on the
 * screen.
 */

static void SetPixelState(pointT pt, pixelStateT state)
{
    if (OutsidePixelBounds(pt)) Error("SetPixelState: pixel off screen");
    pixels[pt.y][pt.x] = state;
}

/*
 * Function: OutsidePixelBounds
 * Usage: if (OutsidePixelBounds(pt)) . . .
 * ----------------------------------------
 * Returns TRUE if pt is not a pixel of the screen.
 */

static bool OutsidePixelBounds(pointT pt)
{
    return (pt.x < 0 || pt.x >= nCols || pt.y < 0 || pt.y >= nRows);
}

/*
 * Function: ReadPicture
 * Usage: ReadPicture(filename);
 * -----------------------------
 * Reads the picture file into the pixel array.  The width of the
 * screen is the length of the longest line; shorter lines are
 * completed with white pixels.
 */

static void ReadPicture(string filename)
{
    FILE *infile;
    string line;
    int x, len;

    infile = fopen(filename, "r");
    if (infile == NULL) Error("Can't open %s", filename);
    nRows = nCols = 0;
    while ((line = ReadLine(infile)) != NULL) {
        len = strlen(line);
        while (len > 0 && line[len - 1] == '\r') len--;
        if (nRows == MaxRows) Error("The picture has too many rows");
        if (len > MaxCols) Error("The picture has too many columns");
        if (len > nCols) nCols = len;
        for (x = 0; x < MaxCols; x++) {
            pixels[nRows][x] = (x < len && line[x] == '#') ? Black : White;
        }
        for (x = 0; x < len; x++) {
            if (line[x] != '#' && line[x] != '.' && line[x] != ' ') {
                Error("Illegal character '%c' in the picture", line[x]);
            }
        }
        nRows++;
        FreeBlock(line);
    }
    fclose(infile);
    if (nRows == 0 || nCols == 0) Error("The picture is empty");
}

/*
 * Function: DisplayPicture
 * Usage: DisplayPicture();
 * ------------------------
 * Prints the pixel array, '#' for black and '.' for white.
 */

static void DisplayPicture(void)
{
    pointT pt;

    printf("\n");
    for (pt.y = 0; pt.y < nRows; pt.y++) {
        for (pt.x = 0; pt.x < nCols; pt.x++) {
            printf("%c", (GetPixelState(pt) == Black) ? '#' : '.');
        }
        printf("\n");
    }
    printf("\n");
}
