#include <stdio.h>
#include <stdint.h>

// Прототипи функцій для роботи з бітами регістра
uint32_t set_bit(uint32_t reg, uint8_t bit);
uint32_t clear_bit(uint32_t reg, uint8_t bit);
uint32_t toggle_bit(uint32_t reg, uint8_t bit);
uint8_t check_bit(uint32_t reg, uint8_t bit);
void print_binary(uint32_t reg);

int main(void) {
    // Початковий стан регістра. Біти: 11 та 8, у першому для початку скидання та перевірки
    uint32_t gpio_reg = (1U << 11) | (1U << 8) | (1U << 0);

    printf("Початковий стан регістра GPIO (HEX: 0x%08X):\n", gpio_reg);
    print_binary(gpio_reg);
    printf("\n");

    // 1. Біт 5 (SET)
    printf("1. Встановлення біта 5 (set_bit):\n");
    gpio_reg = set_bit(gpio_reg, 5);
    print_binary(gpio_reg);
    printf("\n");

    // 2. Біт 11 (CLEAR)
    printf("2. Скидання біта 11 (clear_bit):\n");
    gpio_reg = clear_bit(gpio_reg, 11);
    print_binary(gpio_reg);
    printf("\n");

    // 3. Біт 3 (TOGGLE)
    printf("3. Інвертування біта 3 (toggle_bit):\n");
    gpio_reg = toggle_bit(gpio_reg, 3);
    print_binary(gpio_reg);
    printf("\n");

    // 4. Перевірка біта 8 (CHECK)
    uint8_t bit8_state = check_bit(gpio_reg, 8);
    printf("4. Перевірка стану біта 8 (check_bit): %u\n", bit8_state);
    printf("Кінцевий стан регістра GPIO (HEX: 0x%08X)\n", gpio_reg);

    return 0;
}

uint32_t set_bit(uint32_t reg, uint8_t bit) {
    return reg | (1U << bit);
}

uint32_t clear_bit(uint32_t reg, uint8_t bit) {
    return reg & ~(1U << bit);
}

uint32_t toggle_bit(uint32_t reg, uint8_t bit) {
    return reg ^ (1U << bit);
}

uint8_t check_bit(uint32_t reg, uint8_t bit) {
    return (reg >> bit) & 1U;
}

void print_binary(uint32_t reg) {
    printf("   ");
    for (int i = 31; i >= 0; i--) {
        printf("%u", (reg >> i) & 1U);
        if (i % 4 == 0 && i != 0) {
            printf(" ");
        }
    }
    printf("\n");
}