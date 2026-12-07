#include <stdio.h>

/* Прототипи всіх функцій до main */
int is_even(int number);
double divide_by_two(int number);
int count_odd_numbers(int number);

int main(void) {
    int count;
    int value;
    int odd_total = 0;

    printf("Введіть кількість чисел для обробки: ");
    if (scanf("%d", &count) != 1 || count <= 0) {
        printf("Помилка: введіть додатне ціле число.\n");
        return 1;
    }

    for (int i = 1; i <= count; i++) {
        printf("\nЧисло #%d: ", i);
        if (scanf("%d", &value) != 1) {
            printf("Помилка введення.\n");
            return 1;
        }

        int even = is_even(value);
        double half = divide_by_two(value);
        odd_total = count_odd_numbers(value);

        printf("Парність: %s\n", even ? "парне" : "непарне");
        printf("Результат ділення на 2: %.2f\n", half);
        printf("Кількість непарних чисел на цей момент: %d\n", odd_total);
    }

    printf("\nПідсумок: усього виявлено непарних чисел — %d.\n", odd_total);
    return 0;
}

/* Перевірка парності (Pass-by-Value): 1 — парне, 0 — непарне */
int is_even(int number) {
    return (number % 2 == 0);
}

/* Ділення числа на два (Pass-by-Value) */
double divide_by_two(int number) {
    return (double)number / 2.0;
}

/* Допоміжна функція зі статичною змінною для накопичення кількості непарних чисел */
int count_odd_numbers(int number) {
    static int odd_count = 0;

    if (number % 2 != 0) {
        odd_count++;
    }

    return odd_count;
}