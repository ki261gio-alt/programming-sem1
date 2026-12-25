#include <stdio.h>
#include <stdint.h>
#include <string.h>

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

    FILE *file = fopen("database.bin", "rb+");
    if (file == NULL) {
        perror("Помилка відкриття файлу database.bin у режимі rb+");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    size_t count = (size_t)fileSize / sizeof(GnssModule);

    if (count == 0) {
        fprintf(stderr, "Файл не містить записів.\n");
        fclose(file);
        return 1;
    }

    printf("У базі %zu записів (індекси від 0 до %zu).\n", count, count - 1);
    printf("Введіть індекс запису для редагування: ");

    size_t index = 0;
    if (scanf("%zu", &index) != 1 || index >= count) {
        fprintf(stderr, "Некоректний індекс запису!\n");
        fclose(file);
        return 1;
    }

    long offset = (long)(index * sizeof(GnssModule));
    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("Помилка позиціонування fseek");
        fclose(file);
        return 1;
    }

    GnssModule mod;
    if (fread(&mod, sizeof(GnssModule), 1, file) != 1) {
        fprintf(stderr, "Помилка читання запису.\n");
        fclose(file);
        return 1;
    }

    printf("\n--- Поточні дані запису [%zu] ---\n", index);
    printf("ID: %u | Сузір'я: %s | Широта: %.4f | Довгота: %.4f | Супутники: %u\n\n",
           mod.id, mod.gnss, mod.latitude, mod.longitude, mod.satellites);

    printf("Введіть нові дані:\n");
    printf("Новий ID: ");
    scanf("%u", &mod.id);

    printf("Нове сузір'я GNSS (без пробілів, до 15 симв.): ");
    scanf("%15s", mod.gnss);

    printf("Нова широта (double): ");
    scanf("%lf", &mod.latitude);

    printf("Нова довгота (double): ");
    scanf("%lf", &mod.longitude);

    unsigned int satTemp = 0;
    printf("Нова кількість видимих супутників (0-255): ");
    scanf("%u", &satTemp);
    mod.satellites = (uint8_t)satTemp;

    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("Помилка позиціонування fseek перед записом");
        fclose(file);
        return 1;
    }

    if (fwrite(&mod, sizeof(GnssModule), 1, file) != 1) {
        fprintf(stderr, "Помилка перезапису структури.\n");
        fclose(file);
        return 1;
    }

    fclose(file);
    printf("\nЗапис [%zu] успішно оновлено на диску (зміщення %ld байтів).\n", index, offset);
    return 0;
}