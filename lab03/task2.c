#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 5

int main(void) {
    int matrix[ROWS][COLS];
    int saddle_count = 0;

    srand((unsigned int)time(NULL));

    // Row-Major Order (зовнішній цикл=рядки, внутрішні =стовпці)
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix[i][j] = rand() % 41 - 20; // діапазон [-20; 20]
        }
    }

    // Виведення матриці
    printf("Згенерована матриця (%dx%d):\n", ROWS, COLS);
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%6d", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    // сідова точка
    for (int i = 0; i < ROWS; i++) {
        // 1. Мінімальне значення в цьому рядку та (лінійний прохід по кеш-лінії)
        int row_min = matrix[i][0];
        for (int j = 1; j < COLS; j++) {
            if (matrix[i][j] < row_min) {
                row_min = matrix[i][j];
            }
        }

        // 2. Перевірка всіх елементі рядка, що дорівнювали row_min (якщо є дублікат)
        for (int j = 0; j < COLS; j++) {
            if (matrix[i][j] == row_min) {
                int is_col_max = 1;
                // Перевірка елемента на максимум у стовпці j
                for (int k = 0; k < ROWS; k++) {
                    if (matrix[k][j] > row_min) {
                        is_col_max = 0;
                        break;
                    }
                }

                if (is_col_max) {
                    printf("Сідлова точка знайдена: значення = %d, координати (рядок: %d, стовпець: %d)\n",
                           matrix[i][j], i, j);
                    saddle_count++;
                }
            }
        }
    }

    if (saddle_count == 0) {
        printf("У даній матриці сідлових точок не виявлено.\n");
    }

    return 0;
}