#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

typedef struct {
    double latitude;
    double longitude;
    uint32_t id;
    char gnss[16];
    uint8_t satellites;
} GnssModule;

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    FILE *file = fopen("database.bin", "rb");
    if (file == NULL) {
        perror("Помилка відкриття файлу database.bin для читання");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    if (fileSize <= 0) {
        fprintf(stderr, "Файл порожній або сталася помилка ftell.\n");
        fclose(file);
        return 1;
    }

    size_t count = (size_t)fileSize / sizeof(GnssModule);
    GnssModule *modules = (GnssModule *)malloc(count * sizeof(GnssModule));
    if (modules == NULL) {
        fprintf(stderr, "Помилка виділення пам'яті.\n");
        fclose(file);
        return 1;
    }

    rewind(file);
    size_t readCount = fread(modules, sizeof(GnssModule), count, file);
    if (readCount != count) {
        fprintf(stderr, "Помилка читання: прочитано %zu з %zu елементів.\n", readCount, count);
        free(modules);
        modules = NULL;
        fclose(file);
        return 1;
    }

    fclose(file);

    printf("Розмір файлу: %ld байтів | Кількість записів: %zu\n\n", fileSize, count);
    printf("=== ВСІ НАВІГАЦІЙНІ МОДУЛІ ===\n");
    printf("+-----+-------+------------+------------+------------+------------+\n");
    printf("| Інд |  ID   | Сузір'я    |  Широта    |  Довгота   | Супутники  |\n");
    printf("+-----+-------+------------+------------+------------+------------+\n");

    double sumLat = 0.0;
    for (size_t i = 0; i < count; i++) {
        printf("| %3zu | %5u | %-10s | %10.4f | %10.4f | %10u |\n",
               i, modules[i].id, modules[i].gnss,
               modules[i].latitude, modules[i].longitude,
               modules[i].satellites);
        sumLat += modules[i].latitude;
    }
    printf("+-----+-------+------------+------------+------------+------------+\n\n");

    printf("=== НЕНАДІЙНИЙ СИГНАЛ (менше 4 супутників) ===\n");
    printf("+-----+-------+------------+------------+------------+------------+\n");
    printf("| Інд |  ID   | Сузір'я    |  Широта    |  Довгота   | Супутники  |\n");
    printf("+-----+-------+------------+------------+------------+------------+\n");

    size_t unreliableCount = 0;
    for (size_t i = 0; i < count; i++) {
        if (modules[i].satellites < 4) {
            printf("| %3zu | %5u | %-10s | %10.4f | %10.4f | %10u |\n",
                   i, modules[i].id, modules[i].gnss,
                   modules[i].latitude, modules[i].longitude,
                   modules[i].satellites);
            unreliableCount++;
        }
    }
    printf("+-----+-------+------------+------------+------------+------------+\n");
    printf("Кількість модулів із ненадійним сигналом: %zu\n", unreliableCount);
    printf("Середня широта (по всіх модулях): %.4f\n", sumLat / count);

    free(modules);
    modules = NULL;
    return 0;
}