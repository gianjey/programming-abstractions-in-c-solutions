/*
 * File: ex13.c
 * ------------
 * Chapter 2, programming exercise 13.
 * Generates the weekly payroll of a company.  The employee data are
 * kept in a payrollT structure, read with GetPayroll (the types and
 * that function are the ones of exercise 12, repeated here so that
 * this file is complete by itself).  For each employee the program
 * displays the name, the gross pay, the tax and the net pay.
 *
 * The tax is computed as follows: the adjusted income is the salary
 * minus one dollar for each withholding exemption, but never less
 * than zero; the tax is 25 percent of the adjusted income.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Constants */

#define ExemptionAmount 1.00
#define TaxRate         0.25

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
static void DisplayPayroll(payrollT payroll);
static double ComputeTax(employeeT emp);

/* Main program */

int main(void)
{
    payrollT payroll;

    payroll = GetPayroll();
    printf("\n");
    DisplayPayroll(payroll);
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
 * Function: DisplayPayroll
 * Usage: DisplayPayroll(payroll);
 * -------------------------------
 * Displays the payroll listing: a heading, a line of hyphens and
 * one line per employee with the name, the gross pay, the tax and
 * the net pay arranged in columns.
 */

static void DisplayPayroll(payrollT payroll)
{
    employeeT emp;
    double tax;
    int i;

    printf("%-24s%-9s%-9s%s\n", "Name", "Gross", "Tax", "Net");
    printf("----------------------------------------------\n");
    for (i = 0; i < payroll->nEmployees; i++) {
        emp = payroll->employees[i];
        tax = ComputeTax(emp);
        printf("%-23s%6.2f - %5.2f = %6.2f\n", emp->name, emp->salary,
               tax, emp->salary - tax);
    }
}

/*
 * Function: ComputeTax
 * Usage: tax = ComputeTax(emp);
 * -----------------------------
 * Returns the tax to withhold from the salary of the employee.
 */

static double ComputeTax(employeeT emp)
{
    double adjustedIncome;

    adjustedIncome = emp->salary - emp->withholding * ExemptionAmount;
    if (adjustedIncome < 0) adjustedIncome = 0;
    return (adjustedIncome * TaxRate);
}
