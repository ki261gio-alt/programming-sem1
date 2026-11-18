int main() {
    // N + 1 байт під нуль-термінатор
    char str[MAX_LEN + 1];

    printf("Введіть речення: ");
    if (fgets(str, sizeof(str), stdin) == NULL) {
        return 1;
    }

    int max_word_len = 0;
    int max_word_start = 0;

    int current_len = 0;
    int current_start = 0;
    int i = 0;

    // Сканування масиву до нуль-термінатора '\0'
    while (str[i] != '\0') {
        if (str[i] != ' ' && str[i] != '\t' && str[i] != '\n' && str[i] != '\r') {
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
        i++;
    }

    // Перевірка, якщо рядок не закінчувався пробілом чи '\n'
    if (current_len > max_word_len) {
        max_word_len = current_len;
        max_word_start = current_start;
    }

    if (max_word_len > 0) {
        printf("Довжина найдовшого слова: %d\n", max_word_len);
        printf("Найдовше слово: ");
        for (int j = 0; j < max_word_len; j++) {
            putchar(str[max_word_start + j]);
        }
        printf("\n");
    } else {
        printf("У введеному рядку не знайдено слів.\n");
    }

    return 0;
}