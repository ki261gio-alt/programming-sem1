#include <stdio.h>
#include <stdlib.h>

// Обов'язкові прототипи функцій
int sum_of_digits(int number, int *total_digits_out);

int main(void) {
    int num;
    int total_digits = 0;

    printf("Введіть 3 цілих числа для обчислення суми їхніх цифр:\n");
    for (int i = 1; i <= 3; i++) {
        printf("Число #%d: ", i);
        if (scanf("%d", &num) != 1) {
            printf("Помилка введення!\n");
            return 1;
        }

        int sum = sum_of_digits(num, &total_digits);
        printf(" -> Сума цифр числа %d = %d (всього оброблено цифр за сесію: %d)\n\n",
               num, sum, total_digits);
    }

    return 0;
}

// Реалізація підпрограми (аргумент number передається за значенням - Pass-by-Value)
int sum_of_digits(int number, int *total_digits_out) {
    // Статична локальна змінна зберігає значення між викликами функції
    static int processed_digits_count = 0;

    int sum = 0;
    int temp = abs(number);

    if (temp == 0) {
        processed_digits_count++;
    } else {
        while (temp > 0) {
            sum += temp % 10;
            temp /= 10;
            processed_digits_count++;
        }
    }

    if (total_digits_out != NULL) {
        *total_digits_out = processed_digits_count;
    }

    return sum;
}