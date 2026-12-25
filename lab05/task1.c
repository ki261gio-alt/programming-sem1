#include <stdio.h>
#include <stddef.h>

int count_even_odd(const int *arr, size_t size, size_t *even_count, size_t *odd_count) {
    if (arr == NULL || even_count == NULL || odd_count == NULL || size == 0) {
        return 1;
    }

    size_t even = 0;
    size_t odd = 0;

    for (size_t i = 0; i < size; i++) {
        if (arr[i] % 2 == 0) {
            even++;
        } else {
            odd++;
        }
    }

    *even_count = even;
    *odd_count = odd;

    return 0;
}

int main(void) {
    int data[] = {12, -7, 0, 4, 15, 22, -3, 8, 9, 10};
    size_t n = sizeof(data) / sizeof(data[0]);

    size_t even = 0;
    size_t odd = 0;

    if (count_even_odd(data, n, &even, &odd) == 0) {
        printf("Кількість елементів у масиві: %llu\n", (unsigned long long)n);
        printf("Кількість парних чисел: %llu\n", (unsigned long long)even);
        printf("Кількість непарних чисел: %llu\n", (unsigned long long)odd);
    } else {
        printf("Помилка: некоректні вхідні параметри або нульовий покажчик!\n");
        return 1;
    }

    return 0;
}