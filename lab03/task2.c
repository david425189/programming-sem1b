#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 5
#define MIN_VAL -50
#define MAX_VAL 50

/* Заповнення матриці псевдовипадковими цілими числами (Row-Major Order) */
static void fill_matrix(int m[ROWS][COLS])
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            m[i][j] = rand() % (MAX_VAL - MIN_VAL + 1) + MIN_VAL;
        }
    }
}

/* Виведення матриці у вигляді таблиці з фіксованою шириною полів */
static void print_matrix(const char *title, int m[ROWS][COLS])
{
    int i, j;
    printf("%s\n", title);
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%6d", m[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

/*
 * Дзеркальне відображення відносно вертикальної осі симетрії:
 * A[i][j] <-> A[i][COLS-1-j]. Для кожного рядка обмінюємо
 * симетричні пари елементів; достатньо пройти лише першу половину стовпців.
 */
static void mirror_vertical(int m[ROWS][COLS])
{
    int i, j, tmp;
    for (i = 0; i < ROWS; i++) {              /* зовнішній цикл: рядки */
        for (j = 0; j < COLS / 2; j++) {      /* внутрішній цикл: стовпці */
            tmp = m[i][j];
            m[i][j] = m[i][COLS - 1 - j];
            m[i][COLS - 1 - j] = tmp;
        }
    }
}

int main(void)
{
    int matrix[ROWS][COLS];

    srand((unsigned)time(NULL));

    fill_matrix(matrix);
    print_matrix("Матриця до обробки:", matrix);

    mirror_vertical(matrix);
    print_matrix("Матриця після дзеркального відображення:", matrix);

    return 0;
}