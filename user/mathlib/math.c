

#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/memlayout.h"
#include "kernel/spinlock.h"
#include "kernel/riscv.h"
#include "kernel/defs.h"
#include "kernel/proc.h"

#include "math.h"

double sin(double x)
{
    double result = 0.0;
    double term = x;

    for (int i = 0; i < 10; i++) {
        result += term;

        term *= -(x * x) /
                ((2 * i + 2) * (2 * i + 3));
    }

    return result;
}

double cos(double x)
{
    double result = 0.0;
    double term = 1.0;

    for (int i = 0; i < 10; i++) {
        result += term;

        term *= -(x * x) /
                ((2 * i + 1) * (2 * i + 2));
    }

    return result;
}

double tan(double x)
{
    double c = cos(x);

    if (abs(c) < 0.000001)
        return 0.0; 

    return sin(x) / c;
}

double sqrt(double a)
{
    if (a < 0.0)
        return -1.0;

    if (a == 0.0)
        return 0.0;

    double x = a;

    for (int i = 0; i < 20; i++) {
        x = 0.5 * (x + a / x);
    }

    return x;
}

double pow(double base, double exponent)
{
    double result = 1.0;

    for (int i = 0; i < exponent; i++) {
        result *= base;
    }

    return result;
}

double abs(double x)
{
    if (x < 0.0)
        return -x;

    return x;
}

uint64 math(void)
{
    printf("[INFO] Kernel/math.c \n");
    return 0;
}