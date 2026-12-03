/*
 * Лабораторна робота №2, Завдання 1
 * Варіант 14
 * Табулювання кусочно-неперервної функції
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

static int compute_y(double x, double *y)
{
    if (x < -2.0) {
        *y = -x - 2.0;
    } else if (x <= 2.0) {
        *y = x / 2.0;
    } else {
        *y = x * x - 3.0;
    }

    return isfinite(*y) ? 1 : 0;
}

int main(void)
{
    double xStart, xEnd, dX;

    printf("Введіть Xstart: ");
    if (scanf("%lf", &xStart) != 1 || !isfinite(xStart)) {
        fprintf(stderr, "Помилка: Xstart має бути скінченним числом.\n");
        return EXIT_FAILURE;
    }

    printf("Введіть Xend: ");
    if (scanf("%lf", &xEnd) != 1 || !isfinite(xEnd)) {
        fprintf(stderr, "Помилка: Xend має бути скінченним числом.\n");
        return EXIT_FAILURE;
    }

    printf("Введіть крок dX: ");
    if (scanf("%lf", &dX) != 1 || !isfinite(dX)) {
        fprintf(stderr, "Помилка: dX має бути скінченним числом.\n");
        return EXIT_FAILURE;
    }

    /* Валідація вхідних параметрів */
    if (!(xStart < xEnd)) {
        fprintf(stderr, "Помилка: має виконуватися умова Xstart < Xend.\n");
        return EXIT_FAILURE;
    }
    if (!(dX > 0.0)) {
        fprintf(stderr, "Помилка: крок dX має бути більшим за 0.\n");
        return EXIT_FAILURE;
    }

    long long steps = (long long)floor((xEnd - xStart) / dX + 1e-9);

    printf("\n");
    printf("%10s | %12s\n", "X", "Y(X)");
    printf("-----------+-------------\n");

    for (long long i = 0; i <= steps; i++) {
        double x = xStart + (double)i * dX;
        if (x > xEnd) {
            x = xEnd;
        }

        double y = 0.0;
        if (compute_y(x, &y)) {
            printf("%10.2lf | %12.4lf\n", x, y);
        } else {
            printf("%10.2lf | %12s\n", x, "[Не визначено]");
        }
    }

    if (xStart + (double)steps * dX < xEnd - 1e-9) {
        double y = 0.0;
        if (compute_y(xEnd, &y)) {
            printf("%10.2lf | %12.4lf\n", xEnd, y);
        } else {
            printf("%10.2lf | %12s\n", xEnd, "[Не визначено]");
        }
    }

    return EXIT_SUCCESS;
}