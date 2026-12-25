#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 15

int main(void) {
    SetConsoleOutputCP(65001);
    int arr[SIZE];
    long long even_idx_product = 1;
    int min_idx = 0;
    int max_idx = 0;

    srand((unsigned int)time(NULL));

    // Випадкові числа в діапазоні [-   50; 50]
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 101 - 50;
    }

    // Виведення вихідного масиву
    printf("Вихідний масив:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%4d ", arr[i]);
    }
    printf("\n\n");

    // Обчислення добутку парних індексів та пошук min і max
    // нульові елементом (min_idx = 0, max_idx = 0)
    for (int i = 0; i < SIZE; i++) {
        if (i % 2 == 0) {
            even_idx_product *= arr[i];
        }
        if (arr[i] < arr[min_idx]) {
            min_idx = i;
        }
        if (arr[i] > arr[max_idx]) {
            max_idx = i;
        }
    }

    printf("Мінімальний елемент: arr[%d] = %d\n", min_idx, arr[min_idx]);
    printf("Максимальний елемент: arr[%d] = %d\n", max_idx, arr[max_idx]);
    printf("Добуток елементів із парними індексами (0, 2, 4...): %lld\n\n", even_idx_product);

    // Обмін місцями мінімального та максимального елемента
    int temp = arr[min_idx];
    arr[min_idx] = arr[max_idx];
    arr[max_idx] = temp;

    // Виведення перетворень
    printf("Масив після обміну min та max елементів:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%4d ", arr[i]);
    }
    printf("\n");

    return 0;
}