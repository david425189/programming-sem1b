#include <stdio.h>
#include <stdint.h>

/* Прототипи функцій */
uint16_t pack_weather_telemetry(uint16_t pressure_offset, uint8_t humidity, uint8_t storm_warning);
void unpack_weather_telemetry(uint16_t packet, uint16_t *pressure_offset, uint8_t *humidity, uint8_t *storm_warning);

int main(void) {
    /* Початкові параметри телеметрії (варіант 14) */
    uint16_t init_pressure_offset = 275; /* Біти 0..8  (9 бітів: 0..511) */
    uint8_t init_humidity = 58;          /* Біти 9..14 (6 бітів: 0..63 без масштабування) */
    uint8_t init_storm_warning = 1;      /* Біт 15     (1 біт: 0..1) */

    printf("Початкові параметри:\n");
    printf("  Зміщення тиску від норми : %u\n", init_pressure_offset);
    printf("  Вологість повітря        : %u%%\n", init_humidity);
    printf("  Штормове попередження    : %u\n", init_storm_warning);

    /* Пакування у 16-бітне беззнакове слово */
    uint16_t packet = pack_weather_telemetry(init_pressure_offset, init_humidity, init_storm_warning);
    printf("\nСформоване слово пакета (HEX): 0x%04X\n", packet);

    /* Розпакування назад у вихідні змінні */
    uint16_t out_pressure_offset = 0;
    uint8_t out_humidity = 0;
    uint8_t out_storm_warning = 0;

    unpack_weather_telemetry(packet, &out_pressure_offset, &out_humidity, &out_storm_warning);

    printf("\nВідновлені параметри після розпакування:\n");
    printf("  Зміщення тиску від норми : %u\n", out_pressure_offset);
    printf("  Вологість повітря        : %u%%\n", out_humidity);
    printf("  Штормове попередження    : %u\n", out_storm_warning);

    /* Підтвердження повної ідентичності */
    if (init_pressure_offset == out_pressure_offset &&
        init_humidity == out_humidity &&
        init_storm_warning == out_storm_warning) {
        printf("\nСтатус: дані ідентичні (пакування та розпакування виконано коректно).\n");
    } else {
        printf("\nСтатус: виявлено розбіжність даних!\n");
    }

    return 0;
}

/* Пакування параметрів у 16-бітне слово за допомогою << та | */
uint16_t pack_weather_telemetry(uint16_t pressure_offset, uint8_t humidity, uint8_t storm_warning) {
    uint16_t word = 0;

    word |= (uint16_t)(pressure_offset & 0x1FFU) << 0;  /* Біти 0..8  (маска 0x1FF — 9 бітів) */
    word |= (uint16_t)(humidity & 0x3FU) << 9;          /* Біти 9..14 (маска 0x3F  — 6 бітів) */
    word |= (uint16_t)(storm_warning & 0x01U) << 15;    /* Біт 15     (маска 0x01  — 1 біт)   */

    return word;
}

/* Розпакування 16-бітного слова за допомогою >> та & */
void unpack_weather_telemetry(uint16_t packet, uint16_t *pressure_offset, uint8_t *humidity, uint8_t *storm_warning) {
    *pressure_offset = (packet >> 0) & 0x1FFU;
    *humidity = (uint8_t)((packet >> 9) & 0x3FU);
    *storm_warning = (uint8_t)((packet >> 15) & 0x01U);
}