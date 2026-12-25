#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    size_t capacity = 8; // Початкова місткість
    size_t count = 0;    // Поточна кількість введених елементів

    int *arr = (int *)malloc(capacity * sizeof(int));
    if (arr == NULL) {
        fprintf(stderr, "Аварійна помилка: дефіцит RAM! Не вдалося виділити початковий буфер.\n");
        return 1;
    }

    printf("Вводьте цілі числа (для зупинки введіть -1):\n");

    int value;
    while (1) {
        printf("Елемент [%zu]: ", count);
        if (scanf("%d", &value) != 1) {
            fprintf(stderr, "Помилка введення. Очікується ціле число.\n");
            free(arr);
            arr = NULL;
            return 1;
        }

        // Ознака зупинки
        if (value == -1) {
            break;
        }

        // Якщо буфер заповнений — збільшуємо його в 1.5
        if (count == capacity) {
            size_t new_capacity = capacity + capacity / 2;
            if (new_capacity <= capacity) {
                new_capacity = capacity + 1;
            }

            // Захисний тимчасової адреси
            int *tmp = (int *)realloc(arr, new_capacity * sizeof(int));
            if (tmp == NULL) {
                fprintf(stderr, "Аварійна помилка: дефіцит RAM під час realloc()!\n");
                free(arr); 
                arr = NULL;
                return 1;
            }

            arr = tmp;
            capacity = new_capacity;
            printf("  [Буфер розширено: нова місткість = %zu елементів]\n", capacity);
        }

        arr[count++] = value;
    }

    printf("\n--- Результат ---\n");
    printf("Фінальна кількість елементів: %zu (місткість буфера: %zu)\n", count, capacity);
    printf("Накопичені дані: ");
    if (count == 0) {
        printf("(порожньо)");
    } else {
        for (size_t i = 0; i < count; i++) {
            printf("%d ", arr[i]);
        }
    }
    printf("\n");

    free(arr);
    arr = NULL;

    return 0;
}