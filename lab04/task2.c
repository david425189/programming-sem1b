#include <stdio.h>
#include <stdint.h>

/* Прототипи функцій */
uint32_t set_bit(uint32_t reg, uint8_t bit);
uint32_t clear_bit(uint32_t reg, uint8_t bit);
uint32_t toggle_bit(uint32_t reg, uint8_t bit);
int check_bit(uint32_t reg, uint8_t bit);
void print_binary(uint32_t reg);

int main(void) {
    /* Початковий стан умовного 32-бітного регістра GPIO */
    /* Біти 8 та 27 попередньо встановлені для наочної перевірки скидання й тестування */
    uint32_t gpio_reg = (UINT32_C(1) << 27) | (UINT32_C(1) << 8) | (UINT32_C(1) << 1) | UINT32_C(1);

    printf("Початковий стан регістра (0x%08X):\n", gpio_reg);
    print_binary(gpio_reg);

    /* 1. Встановити біт 13 */
    printf("\n1. Встановлення біта 13:\n");
    gpio_reg = set_bit(gpio_reg, 13);
    print_binary(gpio_reg);

    /* 2. Скинути біт 8 */
    printf("\n2. Скидання біта 8:\n");
    gpio_reg = clear_bit(gpio_reg, 8);
    print_binary(gpio_reg);

    /* 3. Інвертувати біт 2 */
    printf("\n3. Інвертування біта 2:\n");
    gpio_reg = toggle_bit(gpio_reg, 2);
    print_binary(gpio_reg);

    /* 4. Перевірити стан біта 27 */
    printf("\n4. Перевірка стану біта 27:\n");
    int bit_state = check_bit(gpio_reg, 27);
    printf("Стан біта 27: %d\n", bit_state);

    printf("\nФінальний стан регістра (0x%08X):\n", gpio_reg);
    print_binary(gpio_reg);

    return 0;
}

/* Встановлення біта N в 1 за допомогою побітового «АБО» */
uint32_t set_bit(uint32_t reg, uint8_t bit) {
    if (bit >= 32) {
        return reg;
    }
    return reg | (UINT32_C(1) << bit);
}

/* Скидання біта N у 0 за допомогою побітового «І» з інверсією маски */
uint32_t clear_bit(uint32_t reg, uint8_t bit) {
    if (bit >= 32) {
        return reg;
    }
    return reg & ~(UINT32_C(1) << bit);
}

/* Перемикання стану біта N за допомогою побітового «XOR» */
uint32_t toggle_bit(uint32_t reg, uint8_t bit) {
    if (bit >= 32) {
        return reg;
    }
    return reg ^ (UINT32_C(1) << bit);
}

/* Перевірка стану біта N (повертає 1 або 0) за допомогою побітового «І» */
int check_bit(uint32_t reg, uint8_t bit) {
    if (bit >= 32) {
        return 0;
    }
    return (reg & (UINT32_C(1) << bit)) != 0;
}

/* Виведення 32 бітів регістра у двійковому вигляді (групами по 4 біти) */
void print_binary(uint32_t reg) {
    for (int i = 31; i >= 0; i--) {
        printf("%u", (reg & (UINT32_C(1) << i)) != 0);
        if (i % 4 == 0 && i != 0) {
            printf(" ");
        }
    }
    printf("\n");
}