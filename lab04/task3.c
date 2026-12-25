#include <stdio.h>
#include <stdint.h>

// Прототипи функцій пакування та розпакування
uint16_t pack_date(uint8_t day, uint8_t month, uint8_t year_offset, uint8_t is_valid);
void unpack_date(uint16_t packet, uint8_t *day, uint8_t *month, uint8_t *year_offset, uint8_t *is_valid);

int main(void) {
    // Тестові вхідні параметри (1 грудня 2026 року, валідна = 1)
    uint8_t orig_day = 1;
    uint8_t orig_month = 12;
    uint8_t orig_year = 26; // 2026 - 2000
    uint8_t orig_valid = 1;

    printf("=== ВИХІДНІ ПАРАМЕТРИ ===\n");
    printf("День: %u, Місяць: %u, Рік (від 2000): %u (20%02u), Валідність: %u\n\n",
           orig_day, orig_month, orig_year, orig_year, orig_valid);

    // Пакування у 16-бітне слово
    uint16_t packed_word = pack_date(orig_day, orig_month, orig_year, orig_valid);
    printf("=== ЗАПАКОВАНИЙ ПАКЕТ ===\n");
    printf("HEX: 0x%04X | DEC: %u\n\n", packed_word, packed_word);

    // Розпакування назад у змінні
    uint8_t dec_day, dec_month, dec_year, dec_valid;
    unpack_date(packed_word, &dec_day, &dec_month, &dec_year, &dec_valid);

    printf("=== ВІДНОВЛЕНІ ПАРАМЕТРИ ===\n");
    printf("День: %u, Місяць: %u, Рік (від 2000): %u (20%02u), Валідність: %u\n",
           dec_day, dec_month, dec_year, dec_year, dec_valid);

    return 0;
}

uint16_t pack_date(uint8_t day, uint8_t month, uint8_t year_offset, uint8_t is_valid) {
    uint16_t packet = 0;
    packet |= ((uint16_t)(day & 0x1F) << 0);          
    packet |= ((uint16_t)(month & 0x0F) << 5);        
    packet |= ((uint16_t)(year_offset & 0x3F) << 9);  
    packet |= ((uint16_t)(is_valid & 0x01) << 15);    
    return packet;
}

void unpack_date(uint16_t packet, uint8_t *day, uint8_t *month, uint8_t *year_offset, uint8_t *is_valid) {
    *day = (packet >> 0) & 0x1F;
    *month = (packet >> 5) & 0x0F;
    *year_offset = (packet >> 9) & 0x3F;
    *is_valid = (packet >> 15) & 0x01;
}