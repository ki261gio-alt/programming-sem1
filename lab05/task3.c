#include <stdio.h>
#include <stddef.h>

int count_zero_crossings(const int *start_ptr, size_t size) {
    if (start_ptr == NULL || size < 2) {
        return 0;
    }

    int crossings = 0;
    const int *end_ptr = start_ptr + (size - 1);
    const int *ptr = start_ptr;

    while (ptr < end_ptr) {
        int current = *ptr;
        int next = *(ptr + 1);

        if ((current > 0 && next < 0) || (current < 0 && next > 0)) {
            crossings++;
            ptrdiff_t idx = ptr - start_ptr;
            printf("Перехід через нуль між елементами %td (%d) та %td (%d)\n",
                   idx, current, idx + 1, next);
        }
        ptr++;
    }

    return crossings;
}

int main(void) {
    int buffer[] = {5, 3, -2, -4, 6, 0, -1, 4, -3};
    size_t n = sizeof(buffer) / sizeof(*buffer);

    printf("Вхідний буфер: ");
    const int *p = buffer;
    const int *end = buffer + n;
    while (p < end) {
        printf("%d ", *p);
        p++;
    }
    printf("\n\n");

    int result = count_zero_crossings(buffer, n);
    printf("\nЗагальна кількість переходів через нуль: %d\n", result);

    return 0;
}