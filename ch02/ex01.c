/*
 * File: ex01.c
 * ------------
 * Chapter 2, programming exercise 1.
 * Defines the enumeration type weekdayT together with the functions
 * NextDay, PreviousDay and IncrementDay.  The main program is a test
 * driver: it prints the neighbors of every day of the week and then
 * lets the user try IncrementDay with any start day and delta.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/*
 * Type: weekdayT
 * --------------
 * The days of the week, represented internally by the integers 0
 * (Sunday) through 6 (Saturday).
 */

typedef enum {
    Sunday, Monday, Tuesday, Wednesday, Thursday, Friday, Saturday
} weekdayT;

/* Constants */

#define DaysPerWeek 7

/* Private function prototypes */

static weekdayT NextDay(weekdayT day);
static weekdayT PreviousDay(weekdayT day);
static weekdayT IncrementDay(weekdayT startDay, int delta);
static string DayName(weekdayT day);

/* Main program */

int main(void)
{
    weekdayT day;
    int start, delta;

    printf("%-10s %-10s %-10s\n", "Previous", "Day", "Next");
    for (day = Sunday; day <= Saturday; day++) {
        printf("%-10s %-10s %-10s\n", DayName(PreviousDay(day)),
               DayName(day), DayName(NextDay(day)));
    }
    printf("\nThis part tests IncrementDay.\n");
    printf("Days are numbered 0 (Sunday) to 6 (Saturday).\n");
    printf("Enter a negative start day to stop.\n");
    while (TRUE) {
        printf("Start day: ");
        start = GetInteger();
        if (start < 0) break;
        if (start >= DaysPerWeek) {
            printf("The day must be between 0 and 6.\n");
            continue;
        }
        printf("Delta: ");
        delta = GetInteger();
        printf("IncrementDay(%s, %d) = %s\n", DayName((weekdayT) start),
               delta, DayName(IncrementDay((weekdayT) start, delta)));
    }
    return 0;
}

/*
 * Function: NextDay
 * Usage: next = NextDay(day);
 * ---------------------------
 * Returns the day of the week that follows day.  The % operator
 * makes Saturday wrap around to Sunday.
 */

static weekdayT NextDay(weekdayT day)
{
    return ((weekdayT) ((day + 1) % DaysPerWeek));
}

/*
 * Function: PreviousDay
 * Usage: prev = PreviousDay(day);
 * -------------------------------
 * Returns the day of the week that precedes day.  Subtracting one
 * would produce -1 for Sunday, so the function instead adds
 * DaysPerWeek - 1, which is the same thing in a cycle of seven and
 * keeps the left operand of % from going negative.
 */

static weekdayT PreviousDay(weekdayT day)
{
    return ((weekdayT) ((day + DaysPerWeek - 1) % DaysPerWeek));
}

/*
 * Function: IncrementDay
 * Usage: day = IncrementDay(startDay, delta);
 * -------------------------------------------
 * Returns the day of the week that comes delta days after startDay.
 * If delta is negative, the function moves backward in time.  The
 * delta is first reduced to the range -6 to +6; adding DaysPerWeek
 * then guarantees a nonnegative left operand for the final %.
 */

static weekdayT IncrementDay(weekdayT startDay, int delta)
{
    int offset;

    offset = delta % DaysPerWeek;
    return ((weekdayT) (((int) startDay + offset + DaysPerWeek) % DaysPerWeek));
}

/*
 * Function: DayName
 * Usage: name = DayName(day);
 * ---------------------------
 * Returns the name of the day as a string.
 */

static string DayName(weekdayT day)
{
    switch (day) {
      case Sunday:    return ("Sunday");
      case Monday:    return ("Monday");
      case Tuesday:   return ("Tuesday");
      case Wednesday: return ("Wednesday");
      case Thursday:  return ("Thursday");
      case Friday:    return ("Friday");
      case Saturday:  return ("Saturday");
      default:        Error("Illegal weekday value");
    }
    return ("");
}
