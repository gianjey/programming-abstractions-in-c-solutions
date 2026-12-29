/*
 * File: ex12.c
 * ------------
 * Chapter 2, programming exercise 12.
 * Defines the type payrollT, a pointer to a record that contains
 * the number of employees and a dynamic array of employeeT values,
 * and the function GetPayroll, which builds such a structure from
 * data entered by the user.  To show that the structure has been
 * built correctly, the test program displays its contents.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/*
 * Type: employeeT
 * ---------------
 * A pointer to the record that describes one employee.  This is the
 * type introduced in the section on dynamic records of the book.
 */

typedef struct {
    string name;
    string title;
    string ssnum;
    double salary;
    int withholding;
} *employeeT;

/*
 * Type: payrollT
 * --------------
 * A pointer to a record that holds the number of employees and a
 * dynamic array with one employeeT value (itself a pointer to the
 * employee's record) for each of them.
 */

typedef struct {
    int nEmployees;
    employeeT *employees;
} *payrollT;

/* Private function prototypes */

static payrollT GetPayroll(void);
static employeeT GetEmployee(void);
static void DisplayPayrollData(payrollT payroll);

/* Main program */

int main(void)
{
    payrollT payroll;

    payroll = GetPayroll();
    DisplayPayrollData(payroll);
    return 0;
}

/*
 * Function: GetPayroll
 * Usage: payroll = GetPayroll();
 * ------------------------------
 * Asks for the number of employees and then for the data of each
 * one, and returns a newly allocated payrollT value that contains
 * them.  Every piece of the structure lives in the heap: the
 * payroll record, the array of employeeT pointers and the employee
 * records themselves.  (The array is given one element more than
 * needed so that the request is never for zero bytes.)
 */

static payrollT GetPayroll(void)
{
    payrollT payroll;
    int i;

    payroll = New(payrollT);
    printf("How many employees: ");
    payroll->nEmployees = GetInteger();
    if (payroll->nEmployees < 0) {
        Error("The number of employees cannot be negative");
    }
    payroll->employees = NewArray(payroll->nEmployees + 1, employeeT);
    for (i = 0; i < payroll->nEmployees; i++) {
        printf("Employee #%d:\n", i + 1);
        payroll->employees[i] = GetEmployee();
    }
    return (payroll);
}

/*
 * Function: GetEmployee
 * Usage: emp = GetEmployee();
 * ---------------------------
 * Reads the data of one employee from the user and returns it as a
 * newly allocated employee record.
 */

static employeeT GetEmployee(void)
{
    employeeT emp;

    emp = New(employeeT);
    printf("  Name: ");
    emp->name = GetLine();
    printf("  Title: ");
    emp->title = GetLine();
    printf("  SSNum: ");
    emp->ssnum = GetLine();
    printf("  Salary: ");
    emp->salary = GetReal();
    printf("  Withholding exemptions: ");
    emp->withholding = GetInteger();
    return (emp);
}

/*
 * Function: DisplayPayrollData
 * Usage: DisplayPayrollData(payroll);
 * -----------------------------------
 * Displays everything stored in the payroll structure.
 */

static void DisplayPayrollData(payrollT payroll)
{
    employeeT emp;
    int i;

    printf("\nThe payroll contains %d employee%s.\n", payroll->nEmployees,
           (payroll->nEmployees == 1) ? "" : "s");
    for (i = 0; i < payroll->nEmployees; i++) {
        emp = payroll->employees[i];
        printf("%s, %s, %s, %.2f, %d\n", emp->name, emp->title,
               emp->ssnum, emp->salary, emp->withholding);
    }
}
