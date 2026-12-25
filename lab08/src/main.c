#include <stdio.h>
#include <stdlib.h>
#include "config.h"
#include "gnss.h"
#include "storage.h"
#include "analysis.h"

#ifdef _WIN32
#include <windows.h>
#endif

static void create_default_db(void) {
    GnssModule modules[] = {
        {49.8397, 24.0297, 1001, "GPS",     8},
        {50.4501, 30.5234, 1002, "Galileo", 3},
        {48.9226, 24.7111, 1003, "GLONASS", 6},
        {46.4825, 30.7233, 1004, "BeiDou",  2},
        {49.9935, 36.2304, 1005, "GPS",     9},
        {48.6208, 22.2879, 1006, "Galileo", 3},
        {49.2331, 28.4682, 1007, "GPS",     5}
    };
    size_t count = sizeof(modules) / sizeof(modules[0]);

    if (storage_save(DB_FILENAME, modules, count) == 0) {
        printf("Створено тестову базу '%s' (%zu записів, sizeof=%zu Б).\n",
               DB_FILENAME, count, sizeof(GnssModule));
    } else {
        printf("Не вдалося зберегти базу даних.\n");
    }
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    int choice = -1;
    while (choice != 0) {
        printf("\n=== МЕНЮ GNSS DATABASE (поріг MIN_SATS=%d) ===\n", MIN_SATS);
        printf("1. Створити початкову базу (7 записів)\n");
        printf("2. Переглянути всі модулі\n");
        printf("3. Фільтрація: ненадійний сигнал (< %d супут.) та середня широта\n", MIN_SATS);
        printf("4. Додатковий аналіз: макс. супутники та середня довгота\n");
        printf("5. Змінити запис на диску (fseek)\n");
        printf("0. Вихід\n");
        printf("Ваш вибір: ");

        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1:
                create_default_db();
                break;

            case 2: {
                size_t count = 0;
                GnssModule *arr = storage_load(DB_FILENAME, &count);
                if (arr != NULL) {
                    analysis_print_all(arr, count);
                    free(arr);
                } else {
                    printf("База не знайдена або порожня. Спочатку виконайте пункт 1.\n");
                }
                break;
            }

            case 3: {
                size_t count = 0;
                GnssModule *arr = storage_load(DB_FILENAME, &count);
                if (arr != NULL) {
                    analysis_filter_unreliable(arr, count);
                    free(arr);
                } else {
                    printf("База не знайдена або порожня.\n");
                }
                break;
            }

            case 4: {
                size_t count = 0;
                GnssModule *arr = storage_load(DB_FILENAME, &count);
                if (arr != NULL) {
                    analysis_max_sats_and_avg_lon(arr, count);
                    free(arr);
                } else {
                    printf("База не знайдена або порожня.\n");
                }
                break;
            }

            case 5: {
                size_t idx = 0;
                GnssModule mod;
                printf("Введіть індекс запису для оновлення: ");
                if (scanf("%zu", &idx) != 1) {
                    printf("Некоректний індекс.\n");
                    break;
                }
                gnss_input(&mod);
                if (storage_update(DB_FILENAME, idx, &mod) == 0) {
                    printf("Запис [%zu] успішно оновлено.\n", idx);
                } else {
                    printf("Помилка оновлення запису [%zu].\n", idx);
                }
                break;
            }

            case 0:
                printf("Завершення роботи. Усього виконано файлових операцій (g_io_ops): %u\n",
                       g_io_ops);
                break;

            default:
                printf("Невідомий пункт меню.\n");
                break;
        }
    }

    return 0;
}