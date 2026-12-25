#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    int n;
    printf("Введіть кількість елементів масиву (N): ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Помилка: некоректний розмір масиву.\n");
        return 1;
    }

    short *arr = (short *)calloc((size_t)n, sizeof(short));
    if (arr == NULL) {
        fprintf(stderr, "Аварійна помилка: дефіцит оперативної пам'яті (RAM)!\n");
        return 1;
    }

    printf("Введіть %d елементів типу short:\n", n);
    for (int i = 0; i < n; i++) {
        printf("arr[%d] = ", i);
        if (scanf("%hd", &arr[i]) != 1) {
            fprintf(stderr, "Помилка введення даних.\n");
            free(arr);
            arr = NULL;
            return 1;
        }
    }

    int local_min_count = 0;
    if (n >= 3) {
        printf("Знайдені локальні мінімуми: ");
        for (int i = 1; i < n - 1; i++) {
            if (arr[i] < arr[i - 1] && arr[i] < arr[i + 1]) {
                printf("%hd (індекс %d)  ", arr[i], i);
                local_min_count++;
            }
        }
        if (local_min_count == 0) {
            printf("відсутні");
        }
        printf("\n");
    } else {
        printf("Масив замалий для пошуку локальних мінімумів (потрібно мінімум 3 елементи).\n");
    }

    printf("Загальна кількість локальних мінімумів: %d\n", local_min_count);

    free(arr);
    arr = NULL;

    return 0;
}