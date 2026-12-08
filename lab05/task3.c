/*
 * Лабораторна робота №5, Завдання 3
 * Варіант 14
 * Зміна знака кожного від'ємного елемента масиву на протилежний (*ptr = -(*ptr))
 * через адресну арифметику покажчиків без квадратних дужок []
 */
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <time.h>

#define ARRAY_SIZE 10

/* Прототипи функцій */
void      fill_buffer_ptr(int *start_ptr, size_t len);
void      print_buffer_ptr(const int *start_ptr, size_t len);
ptrdiff_t negate_negatives_ptr(int *start_ptr, size_t len, size_t *modified_count);

int main(void) {
    int buffer[ARRAY_SIZE];
    int *base_ptr = buffer;

    srand((unsigned int)time(NULL));
    fill_buffer_ptr(base_ptr, ARRAY_SIZE);

    printf("=== Обробка буфера через адресну арифметику без [] (Варіант 14) ===\n\n");
    printf("Початковий буфер (%d елементів):\n", ARRAY_SIZE);
    print_buffer_ptr(base_ptr, ARRAY_SIZE);

    size_t modified = 0;
    ptrdiff_t processed_span = negate_negatives_ptr(base_ptr, ARRAY_SIZE, &modified);

    if (processed_span < 0) {
        fprintf(stderr, "Помилка: некоректний покажчик або розмір буфера.\n");
        return 1;
    }

    printf("\nБуфер ПІСЛЯ зміни знака від'ємних елементів:\n");
    print_buffer_ptr(base_ptr, ARRAY_SIZE);

    printf("\nСтатистика проходу по пам'яті:\n");
    printf("Пройдена відстань (ptr - start_ptr, ptrdiff_t): %td елементів\n", processed_span);
    printf("Кількість змінених від'ємних елементів         : %zu\n", modified);

    return 0;
}

void fill_buffer_ptr(int *start_ptr, size_t len) {
    if (start_ptr == NULL || len == 0) {
        return;
    }

    int *end_ptr = start_ptr + len;
    for (int *ptr = start_ptr; ptr < end_ptr; ptr++) {
        *ptr = (rand() % 101) - 50; /* Діапазон [-50; +50] */
    }
}

void print_buffer_ptr(const int *start_ptr, size_t len) {
    if (start_ptr == NULL || len == 0) {
        return;
    }

    for (size_t i = 0; i < len; i++) {
        printf("%5d", *(start_ptr + i)); /* Зміщення зі збереженням бази: *(ptr + i) */
    }
    printf("\n");
}

ptrdiff_t negate_negatives_ptr(int *start_ptr, size_t len, size_t *modified_count) {
    if (start_ptr == NULL || modified_count == NULL) {
        return -1;
    }

    size_t count = 0;
    int *end_ptr = start_ptr + len; /* Гранична адреса (один елемент за кінцем буфера) */
    int *ptr = start_ptr;

    /* Рух ітератора ptr++ зі строгим контролем меж буфера (ptr < end_ptr) */
    while (ptr < end_ptr) {
        if (*ptr < 0) {
            *ptr = -(*ptr);
            count++;
        }
        ptr++;
    }

    *modified_count = count;
    return ptr - start_ptr; /* Різниця покажчиків системного типу ptrdiff_t */
}