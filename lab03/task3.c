#include <stdio.h>

#define MAX_LEN 255

// функція для перевірки чи є цей символ роздільним
int is_delimiter(char c) {
    return (c == ' ' || c == '\t' || c == '\n' || c == '\r' ||
            c == '.' || c == ',' || c == '!' || c == '?' || c == ';' || c == ':');
}

int main(void) {
    char str[MAX_LEN + 1]; // Буфер N + 1 байт для нуль термінатора
    char longest_word[MAX_LEN + 1];
    
    int max_word_len = 0;
    int max_word_start = -1;
    
    int current_len = 0;
    int current_start = 0;

    printf("Введіть речення: ");
    if (fgets(str, sizeof(str), stdin) == NULL) {
        printf("Помилка зчитування рядка.\n");
        return 1;
    }

    // Покрокове сканування вручну аж до байта \0
    int i = 0;
    while (1) {
        char c = str[i];

        if (!is_delimiter(c) && c != '\0') {
            if (current_len == 0) {
                current_start = i;
            }
            current_len++;
        } else {
            if (current_len > max_word_len) {
                max_word_len = current_len;
                max_word_start = current_start;
            }
            current_len = 0;
        }

        if (c == '\0') {
            break;
        }
        i++;
    }

    if (max_word_len > 0) {
        // Копіювання найдовшого слова в окремий буфер
        for (int j = 0; j < max_word_len; j++) {
            longest_word[j] = str[max_word_start + j];
        }
        // Завершальний нуль-термінатор (обов'язково)
        longest_word[max_word_len] = '\0';

        printf("Найдовше слово: \"%s\"\n", longest_word);
        printf("Довжина слова: %d символів\n", max_word_len);
    } else {
        printf("У введеному рядку слів не знайдено.\n");
    }

    return 0;
}