#include <stdio.h>
#include <stdint.h>

#define BIT_SET_POS    10
#define BIT_CLEAR_POS  6
#define BIT_TOGGLE_POS 22
#define BIT_CHECK_POS  3

void configure_register(uint32_t *reg) {
    if (reg == NULL) {
        return;
    }

    // 1. Встановити біт 10 у 1 через OR
    *reg |= (1U << BIT_SET_POS);

    // 2. Скинути біт 6 у 0 через AND з інверсією маски
    *reg &= ~(1U << BIT_CLEAR_POS);

    // 3. Інвертувати біт 22 через XOR
    *reg ^= (1U << BIT_TOGGLE_POS);
}

int check_status_flag(const uint32_t *reg, uint8_t bit_pos) {
    if (reg == NULL || bit_pos >= 32) {
        return -1; // Код помилки
    }
    return ((*reg >> bit_pos) & 1U) ? 1 : 0;
}

void print_binary_32(uint32_t val) {
    for (int i = 31; i >= 0; i--) {
        printf("%u", (val >> i) & 1U);
        if (i % 4 == 0 && i != 0) {
            printf(" ");
        }
    }
}

int main(void) {
    // Початковий стан регістра: увімкнені біти 3, 6 та 22 для наочності
    uint32_t ctrl_reg = (1U << 3) | (1U << 6) | (1U << 22);

    printf("До модифікації:\n");
    printf("HEX: 0x%08X\n", ctrl_reg);
    printf("BIN: ");
    print_binary_32(ctrl_reg);
    printf("\nСтан біта %d: %d\n\n", BIT_CHECK_POS, check_status_flag(&ctrl_reg, BIT_CHECK_POS));

    configure_register(&ctrl_reg);

    printf("Після модифікації (set 10, clear 6, toggle 22):\n");
    printf("HEX: 0x%08X\n", ctrl_reg);
    printf("BIN: ");
    print_binary_32(ctrl_reg);
    printf("\nСтан біта %d: %d\n", BIT_CHECK_POS, check_status_flag(&ctrl_reg, BIT_CHECK_POS));

    return 0;
}