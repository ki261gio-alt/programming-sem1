#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 15

int main() {
    int arr[SIZE];
    srand((unsigned int)time(NULL));

    // Заповнення масиву числами з діапазону [-50; 50]
    printf("Вихідний масив:\n");
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 101 - 50;
        printf("%4d ", arr[i]);
    }
    printf("\n\n");

    // 1. Добуток елементів із парними індексами (0, 2, 4, ...)
    // Використовуємо long long, щоб уникнути переповнення
    long long even_idx_product = 1;
    for (int i = 0; i < SIZE; i += 2) {
        even_idx_product *= arr[i];
    }

    // 2. Пошук індексів мінімального та максимального елементів
    // Обов'язкова ініціалізація значенням нульового елемента
    int min_val = arr[0], max_val = arr[0];
    int min_idx = 0, max_idx = 0;

    for (int i = 1; i < SIZE; i++) {
        if (arr[i] < min_val) {
            min_val = arr[i];
            min_idx = i;
        }
        if (arr[i] > max_val) {
            max_val = arr[i];
            max_idx = i;
        }
    }

    printf("Добуток елементів з парними індексами: %lld\n", even_idx_product);
    printf("Мінімальний елемент: %d (індекс %d)\n", min_val, min_idx);
    printf("Максимальний елемент: %d (індекс %d)\n\n", max_val, max_idx);

    // Обмін місцями мінімального та максимального елементів
    int temp = arr[min_idx];
    arr[min_idx] = arr[max_idx];
    arr[max_idx] = temp;

    printf("Масив після обміну min та max:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%4d ", arr[i]);
    }
    printf("\n");

    return 0;
}