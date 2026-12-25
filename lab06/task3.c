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

    int n;
    printf("Введіть розмір симетричної матриці N (ціле число > 0): ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Помилка: розмір матриці має бути додатним цілим числом.\n");
        return 1;
    }

    int **matrix = (int **)malloc((size_t)n * sizeof(int *));
    if (matrix == NULL) {
        fprintf(stderr, "Аварійна помилка: дефіцит RAM для масиву покажчиків!\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        matrix[i] = (int *)malloc((size_t)(i + 1) * sizeof(int));
        if (matrix[i] == NULL) {
            fprintf(stderr, "Аварійна помилка: дефіцит RAM для рядка %d!\n", i);
            for (int k = 0; k < i; k++) {
                free(matrix[k]);
                matrix[k] = NULL;
            }
            free(matrix);
            matrix = NULL;
            return 1;
        }
    }

    // i * 10 + j
    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= i; j++) {
            matrix[i][j] = (i + 1) * 10 + (j + 1);
        }
    }

    // матриця N x N
    printf("\nСиметрична матриця %dx%d (пам'ять виділена лише під нижній трикутник):\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int val = (j <= i) ? matrix[i][j] : matrix[j][i];
            printf("%4d ", val);
        }
        printf("\n");
    }

    for (int i = 0; i < n; i++) {
        free(matrix[i]); 
        matrix[i] = NULL;
    }
    free(matrix);
    matrix = NULL;

    printf("\nУсі блоки пам'яті успішно звільнено.\n");
    return 0;
}