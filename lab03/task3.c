#include <stdio.h>

#define MAX_LEN 100                 /* N: максимальна кількість символів у тексті */
#define BUF_SIZE (MAX_LEN + 1)      /* буфер N+1 байт: N символів + '\0' */

/* Пробільні символи, які розділяють слова */
static int is_space(char c)
{
    return c == ' ' || c == '\t';
}

/* Ручне обчислення довжини рядка (без strlen) */
static int my_length(const char *s)
{
    int n = 0;
    while (s[n] != '\0') {
        n++;
    }
    return n;
}

/* Ручне видалення символу нового рядка, який fgets залишає в буфері */
static void strip_newline(char *s)
{
    int i = 0;
    while (s[i] != '\0') {
        if (s[i] == '\n' || s[i] == '\r') {
            s[i] = '\0';
            return;
        }
        i++;
    }
}

/*
 * Видаляє перше і останнє слово речення.
 * Слова розділені одним або кількома пробілами.
 * Модифікація виконується на місці, нуль-термінатор зберігається.
 */
static void remove_first_and_last_word(char *s)
{
    int n = my_length(s);
    int i = 0;      /* кінець першого слова */
    int j = 0;      /* початок другого слова (або кінець другого слова) */
    int k;
    int last_start;
    int end;

    /* Пропускаємо початкові пробіли */
    while (s[i] != '\0' && is_space(s[i])) {
        i++;
    }
    if (s[i] == '\0') {             /* рядок порожній або містить лише пробіли */
        s[0] = '\0';
        return;
    }

    /* Проходимо перше слово */
    while (s[i] != '\0' && !is_space(s[i])) {
        i++;
    }

    /* Пропускаємо пробіли після першого слова */
    j = i;
    while (s[j] != '\0' && is_space(s[j])) {
        j++;
    }
    if (s[j] == '\0') {             /* у рядку лише одне слово */
        s[0] = '\0';
        return;
    }

    /* Знаходимо початок останнього слова, рухаючись з кінця */
    k = n - 1;
    while (k >= 0 && is_space(s[k])) {
        k--;
    }
    while (k >= 0 && !is_space(s[k])) {
        k--;
    }
    last_start = k + 1;

    /* Відкидаємо пробіли перед останнім словом */
    end = last_start;
    while (end > j && is_space(s[end - 1])) {
        end--;
    }

    /* Зсуваємо середню частину [j, end) на початок рядка */
    for (k = 0; j + k < end; k++) {
        s[k] = s[j + k];
    }
    s[k] = '\0';                    /* коректний нуль-термінатор у кінці */
}

int main(void)
{
    char str[BUF_SIZE];

    printf("Введіть текст (до %d символів): ", MAX_LEN);
    if (fgets(str, sizeof(str), stdin) == NULL) {
        printf("Помилка читання.\n");
        return 1;
    }
    strip_newline(str);

    printf("Вихідний текст:   \"%s\"\n", str);
    printf("Довжина:          %d\n", my_length(str));

    remove_first_and_last_word(str);

    printf("Результат:        \"%s\"\n", str);
    printf("Довжина:          %d\n", my_length(str));

    return 0;
}