/*
 * Лабораторна робота №5, Завдання 2
 * Варіант 14
 * Модифікація 32-бітного апаратного регістра «на місці» через покажчик:
 * set bit 13, clear bit 4, toggle bit 11, check bit 29
 */
#include <stdio.h>
#include <stdint.h>

#define BIT_CONFIG 13U
#define BIT_LOCK    4U
#define BIT_MODE   11U
#define BIT_STATUS 29U

/* Прототипи функцій */
void configure_register(uint32_t *reg);
int  check_status_flag(const uint32_t *reg, uint8_t bit_pos);
void print_binary32(uint32_t reg);

int main(void) {
    /* Початковий стан регістра: встановлені біти 29, 11 та 4; біт 13 скинутий у 0 */
    uint32_t hw_reg = (1U << 29) | (1U << 11) | (1U << 4) | 0x00000008U;

    printf("=== Демонстрація роботи з 32-бітним регістром (Варіант 14) ===\n\n");

    /* 1. Вивід стану ДО модифікації */
    printf("Стан регістра ДО модифікації:\n");
    printf("HEX: 0x%08X\n", hw_reg);
    printf("BIN: ");
    print_binary32(hw_reg);

    /* 2. Модифікація регістра «на місці» за адресою */
    configure_register(&hw_reg);

    /* 3. Вивід стану ПІСЛЯ модифікації (set 13, clear 4, toggle 11) */
    printf("\nСтан регістра ПІСЛЯ модифікації:\n");
    printf("HEX: 0x%08X\n", hw_reg);
    printf("BIN: ");
    print_binary32(hw_reg);

    /* 4. Перевірка статусного біта 29 */
    int bit29 = check_status_flag(&hw_reg, BIT_STATUS);
    printf("\nСтан статусного біта %u: %d\n", BIT_STATUS, bit29);

    return 0;
}

void configure_register(uint32_t *reg) {
    if (reg == NULL) {
        return;
    }

    /* 1. Встановити біт 13 в 1 через побітове АБО */
    *reg |= (1U << BIT_CONFIG);

    /* 2. Скинути біт 4 в 0 через побітове І з інверсією маски */
    *reg &= ~(1U << BIT_LOCK);

    /* 3. Інвертувати біт 11 через побітове XOR */
    *reg ^= (1U << BIT_MODE);
}

int check_status_flag(const uint32_t *reg, uint8_t bit_pos) {
    if (reg == NULL || bit_pos >= 32U) {
        return 0;
    }
    return (int)((*reg >> bit_pos) & 1U);
}

void print_binary32(uint32_t reg) {
    for (int i = 31; i >= 0; i--) {
        printf("%u", (reg >> i) & 1U);
        if (i % 4 == 0 && i != 0) {
            printf(" ");
        }
    }
    printf("\n");
}