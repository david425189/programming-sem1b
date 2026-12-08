/*
 * Лабораторна робота №5, Завдання 1
 * Варіант 14
 * Модифікація двох дробових чисел у пам'яті через передані адреси:
 * більше число подвоюється, менше — ділиться навпіл.
 */
#include <stdio.h>
#include <math.h>

/* Прототип підпрограми */
int transform_pair(double *a, double *b, const double *factor);

int main(void) {
    double x = 0.0;
    double y = 0.0;
    const double scale_factor = 2.0;

    printf("=== Модифікація пари дробових чисел за адресою (Варіант 14) ===\n");
    printf("Введіть два дробові числа (x та y): ");
    if (scanf("%lf %lf", &x, &y) != 2) {
        fprintf(stderr, "Помилка: некоректне введення дробових чисел.\n");
        return 1;
    }

    printf("\nДо виклику функції : x = %.4f, y = %.4f\n", x, y);

    /* Передача адрес локальних змінних через оператор & */
    int status = transform_pair(&x, &y, &scale_factor);
    if (status != 0) {
        fprintf(stderr, "Помилка обробки: передано NULL або некоректні вхідні межі.\n");
        return 1;
    }

    printf("Після виклику функції: x = %.4f, y = %.4f\n", x, y);

    return 0;
}

int transform_pair(double *a, double *b, const double *factor) {
    /* Перевірка покажчиків на NULL та валідності числових меж (isfinite, factor > 0) */
    if (a == NULL || b == NULL || factor == NULL) {
        return 1;
    }
    if (!isfinite(*a) || !isfinite(*b) || !isfinite(*factor) || *factor <= 0.0) {
        return 1;
    }

    /* Розіменування покажчиків ліворуч від знака присвоєння */
    if (*a > *b) {
        *a = (*a) * (*factor);
        *b = (*b) / (*factor);
    } else if (*b > *a) {
        *b = (*b) * (*factor);
        *a = (*a) / (*factor);
    } else {
        /* Якщо числа рівні: перше подвоюється, друге ділиться навпіл */
        *a = (*a) * (*factor);
        *b = (*b) / (*factor);
    }

    return 0;
}