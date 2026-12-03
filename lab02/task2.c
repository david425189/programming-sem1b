/*
 * Лабораторна робота №2, Завдання 1
 * Варіант 14
 * Табулювання кусочно-неперервної функції
 */

#include <stdio.h>
#include <math.h>

#define MAX_ITERATIONS 100000

int main(void)
{
    double x = 0.0;
    double eps = 0.0;

    printf("Введіть аргумент X: ");
    if (scanf("%lf", &x) != 1) {
        fprintf(stderr, "Помилка: X має бути дійсним числом.\n");
        return 1;
    }

    printf("Введіть точність eps (наприклад, 1e-5 або 1e-7): ");
    if (scanf("%lf", &eps) != 1) {
        fprintf(stderr, "Помилка: eps має бути дійсним числом.\n");
        return 1;
    }
    if (eps <= 0.0 || eps >= 1.0) {
        fprintf(stderr, "Помилка: точність eps має задовольняти 0 < eps < 1.\n");
        return 1;
    }

    if (!isfinite(x)) {
        fprintf(stderr, "Помилка: X = %g не належить області збіжності ряду.\n", x);
        return 1;
    }

    double term = 1.0;
    double sum = 0.0;
    int n = 0;
    int timeout = 0;
    int overflow = 0;

    while (fabs(term) >= eps) {
        sum += term;
        n++;

        term = term * (-x * x) / n;

        if (!isfinite(term)) {
            overflow = 1;
            break;
        }

        if (n >= MAX_ITERATIONS && fabs(term) >= eps) {
            timeout = 1;
            break;
        }
    }

    if (overflow) {
        printf("\nПОПЕРЕДЖЕННЯ: при обчисленні член ряду переповнився. "
               "Результат не визначено.\n");
    } else if (timeout) {
        printf("\nПОПЕРЕДЖЕННЯ: ліміт %d ітерацій вичерпано, "
               "точність eps не досягнута.\n", MAX_ITERATIONS);
    }

    double reference = exp(-x * x);
    double abs_error = fabs(sum - reference);

    printf("\n");
    printf("----------------------------------------------\n");
    printf("X                          : %.6f\n", x);
    printf("Точність eps               : %.2e\n", eps);
    printf("Сума ряду S(X)             : %.10f\n", sum);
    printf("Точне значення exp(-X^2)   : %.10f\n", reference);
    printf("Абсолютна похибка          : %.3e\n", abs_error);
    printf("Кількість ітерацій         : %d\n", n);
    printf("----------------------------------------------\n");

    return (overflow || timeout) ? 2 : 0;
}