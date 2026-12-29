/*
 * File: simplify.c
 * ----------------
 * Exercise 14.10: this file implements Simplify.  The expression is
 * converted into a polynomial, represented as a linked list of
 * coefficients, and the polynomial is converted back into an
 * expression.  All the simplification happens by itself in the
 * arithmetic on the coefficients: terms of the same degree are
 * added together and terms multiplied by zero vanish.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "exp.h"
#include "simplify.h"

/*
 * Type: polyT
 * -----------
 * A polynomial is a linked list of integer coefficients: the first
 * cell holds the constant term, the next one the coefficient of
 * x, the next one the coefficient of x^2, and so on.  The lists
 * are immutable and never end with a zero coefficient, so the zero
 * polynomial is the empty list (NULL).  In recursive terms, the
 * list (c . rest) is the polynomial c + x * rest.
 */

typedef struct polyCellT {
    int coef;
    struct polyCellT *link;
} *polyT;

/*
 * Type: conversionT
 * -----------------
 * State of a conversion from expression to polynomial: the name
 * of the variable found so far (NULL if none yet) and a flag that
 * becomes TRUE when the expression turns out not to be a
 * polynomial.
 */

typedef struct {
    string var;
    bool failed;
} conversionT;

/* Private function prototypes */

static polyT ExpToPoly(expressionADT exp, conversionT *cv);
static expressionADT PolyToExp(polyT poly, string var);
static expressionADT TermToExp(int coef, int degree, string var);
static polyT PolyCons(int coef, polyT rest);
static polyT PolyAdd(polyT p1, polyT p2);
static polyT PolyScale(int k, polyT p);
static polyT PolyMultiply(polyT p1, polyT p2);
static polyT PolyDivide(polyT p1, polyT p2, conversionT *cv);
static polyT PolyPower(polyT p1, polyT p2, conversionT *cv);
static bool DividesAll(int k, polyT p);
static polyT PolyQuotient(polyT p, int k);

/* Exported entries */

expressionADT Simplify(expressionADT exp)
{
    conversionT cv;
    polyT poly;

    cv.var = NULL;
    cv.failed = FALSE;
    poly = ExpToPoly(exp, &cv);
    if (cv.failed) return (exp);
    return (PolyToExp(poly, cv.var));
}

/* Private functions */

/*
 * Function: ExpToPoly
 * Usage: poly = ExpToPoly(exp, &cv);
 * ----------------------------------
 * This function converts exp into a polynomial.  A constant n is
 * the list (n); the variable is the list (0 1); the polynomials of
 * the operands of a compound are combined according to the
 * operator.  The first identifier met becomes the variable of the
 * polynomial; a different identifier, or an operation that does
 * not yield a polynomial, sets cv->failed, and the value returned
 * is then meaningless.
 */

static polyT ExpToPoly(expressionADT exp, conversionT *cv)
{
    polyT lhs, rhs;

    if (cv->failed) return (NULL);
    switch (ExpType(exp)) {
      case IntegerType:
        return (PolyCons(ExpInteger(exp), NULL));
      case IdentifierType:
        if (cv->var == NULL) cv->var = ExpIdentifier(exp);
        if (!StringEqual(cv->var, ExpIdentifier(exp))) {
            cv->failed = TRUE;
            return (NULL);
        }
        return (PolyCons(0, PolyCons(1, NULL)));
      case CompoundType:
        break;
    }
    if (ExpOperator(exp) == '=') {
        cv->failed = TRUE;
        return (NULL);
    }
    lhs = ExpToPoly(ExpLHS(exp), cv);
    rhs = ExpToPoly(ExpRHS(exp), cv);
    if (cv->failed) return (NULL);
    switch (ExpOperator(exp)) {
      case '+': return (PolyAdd(lhs, rhs));
      case '-': return (PolyAdd(lhs, PolyScale(-1, rhs)));
      case '*': return (PolyMultiply(lhs, rhs));
      case '/': return (PolyDivide(lhs, rhs, cv));
      case '^': return (PolyPower(lhs, rhs, cv));
      default:  cv->failed = TRUE; return (NULL);
    }
}

/*
 * Function: PolyToExp
 * Usage: exp = PolyToExp(poly, var);
 * ----------------------------------
 * This function builds the expression of a polynomial in the
 * variable var.  The terms with a zero coefficient are left out
 * and the others are joined from the highest degree down; a term
 * with a negative coefficient is subtracted instead of added,
 * except the first one, which keeps its negative coefficient
 * because there is no unary minus.  The zero polynomial is the
 * constant 0.
 */

static expressionADT PolyToExp(polyT poly, string var)
{
    expressionADT exp;
    polyT p;
    int *coefs, i, degree;

    degree = -1;
    for (p = poly; p != NULL; p = p->link) degree++;
    if (degree < 0) return (NewIntegerExp(0));
    coefs = NewArray(degree + 1, int);
    for (p = poly, i = 0; p != NULL; p = p->link, i++) {
        coefs[i] = p->coef;
    }
    exp = TermToExp(coefs[degree], degree, var);
    for (i = degree - 1; i >= 0; i--) {
        if (coefs[i] > 0) {
            exp = NewCompoundExp('+', exp, TermToExp(coefs[i], i, var));
        } else if (coefs[i] < 0) {
            exp = NewCompoundExp('-', exp, TermToExp(-coefs[i], i, var));
        }
    }
    FreeBlock(coefs);
    return (exp);
}

/*
 * Function: TermToExp
 * Usage: exp = TermToExp(coef, degree, var);
 * ------------------------------------------
 * This function builds the expression of the term coef * var ^
 * degree, leaving out a coefficient equal to 1, an exponent equal
 * to 1 and the power itself when the degree is 0.
 */

static expressionADT TermToExp(int coef, int degree, string var)
{
    expressionADT power;

    if (degree == 0) return (NewIntegerExp(coef));
    power = NewIdentifierExp(var);
    if (degree > 1) {
        power = NewCompoundExp('^', power, NewIntegerExp(degree));
    }
    if (coef == 1) return (power);
    return (NewCompoundExp('*', NewIntegerExp(coef), power));
}

/*
 * Function: PolyCons
 * Usage: poly = PolyCons(coef, rest);
 * -----------------------------------
 * This function returns the polynomial coef + x * rest.  It is
 * the only place where cells are allocated, and it refuses to
 * create a list that would end with a zero coefficient.
 */

static polyT PolyCons(int coef, polyT rest)
{
    polyT poly;

    if (coef == 0 && rest == NULL) return (NULL);
    poly = New(polyT);
    poly->coef = coef;
    poly->link = rest;
    return (poly);
}

/*
 * Functions: PolyAdd, PolyScale, PolyMultiply
 * Usage: poly = PolyAdd(p1, p2);
 *        poly = PolyScale(k, p);
 *        poly = PolyMultiply(p1, p2);
 * -------------------------------------------
 * These functions return the sum of two polynomials, the product
 * of a polynomial by the integer k and the product of two
 * polynomials.  They follow the recursive structure of the lists.
 * For the product, writing p1 as c + x * rest gives
 *
 *     p1 * p2 = c * p2 + x * (rest * p2)
 *
 * and multiplying by x is just a PolyCons with a zero coefficient.
 */

static polyT PolyAdd(polyT p1, polyT p2)
{
    if (p1 == NULL) return (p2);
    if (p2 == NULL) return (p1);
    return (PolyCons(p1->coef + p2->coef, PolyAdd(p1->link, p2->link)));
}

static polyT PolyScale(int k, polyT p)
{
    if (p == NULL) return (NULL);
    return (PolyCons(k * p->coef, PolyScale(k, p->link)));
}

static polyT PolyMultiply(polyT p1, polyT p2)
{
    if (p1 == NULL || p2 == NULL) return (NULL);
    return (PolyAdd(PolyScale(p1->coef, p2),
                    PolyCons(0, PolyMultiply(p1->link, p2))));
}

/*
 * Function: PolyDivide
 * Usage: poly = PolyDivide(p1, p2, &cv);
 * --------------------------------------
 * This function returns p1 / p2 in the only case that is handled:
 * p2 is a nonzero constant that divides every coefficient of p1
 * exactly.  (With integer arithmetic x / 2 is not the same as a
 * polynomial with a truncated coefficient, so it must stay as it
 * is.)  In all other cases the conversion fails.
 */

static polyT PolyDivide(polyT p1, polyT p2, conversionT *cv)
{
    if (p2 == NULL || p2->link != NULL || !DividesAll(p2->coef, p1)) {
        cv->failed = TRUE;
        return (NULL);
    }
    return (PolyQuotient(p1, p2->coef));
}

/*
 * Function: PolyPower
 * Usage: poly = PolyPower(p1, p2, &cv);
 * -------------------------------------
 * This function returns p1 raised to p2, which must be a constant
 * greater than or equal to zero; otherwise the conversion fails.
 */

static polyT PolyPower(polyT p1, polyT p2, conversionT *cv)
{
    polyT result;
    int i, n;

    if (p2 == NULL) {
        n = 0;
    } else if (p2->link == NULL && p2->coef > 0) {
        n = p2->coef;
    } else {
        cv->failed = TRUE;
        return (NULL);
    }
    result = PolyCons(1, NULL);
    for (i = 0; i < n; i++) {
        result = PolyMultiply(result, p1);
    }
    return (result);
}

/*
 * Functions: DividesAll, PolyQuotient
 * Usage: if (DividesAll(k, p)) poly = PolyQuotient(p, k);
 * -------------------------------------------------------
 * DividesAll returns TRUE if every coefficient of p is a multiple
 * of the nonzero integer k; PolyQuotient returns the polynomial
 * whose coefficients are those of p divided by k.
 */

static bool DividesAll(int k, polyT p)
{
    if (p == NULL) return (TRUE);
    return (p->coef % k == 0 && DividesAll(k, p->link));
}

static polyT PolyQuotient(polyT p, int k)
{
    if (p == NULL) return (NULL);
    return (PolyCons(p->coef / k, PolyQuotient(p->link, k)));
}
