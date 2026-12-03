#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 15
#define MIN_VAL -50
#define MAX_VAL 50

int main(void) {
    int arr[SIZE];
    int i, j;
    int inversions = 0;

    /* Ініціалізація генератора псевдовипадкових чисел */
    srand((unsigned)time(NULL));

    /* Заповнення масиву числами з діапазону [-50; 50] */
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % (MAX_VAL - MIN_VAL + 1) + MIN_VAL;
    }

    /* Виведення вихідного масиву в один рядок */
    printf("Вихідний масив: ");
    for (i = 0; i < SIZE; i++) {
        printf("%4d", arr[i]);
    }
    printf("\n");

    /* Підрахунок інверсій: пари (i, j), де i < j і arr[i] > arr[j] */
    for (i = 0; i < SIZE - 1; i++) {
        for (j = i + 1; j < SIZE; j++) {
            if (arr[i] > arr[j]) {
                inversions++;
            }
        }
    }

    printf("Кількість інверсій: %d\n", inversions);

    /* Масив не модифікується, тому його стан після обробки той самий */
    printf("Стан масиву після обробки:  ");
    for (i = 0; i < SIZE; i++) {
        printf("%4d", arr[i]);
    }
    printf("\n");

    return 0;
}