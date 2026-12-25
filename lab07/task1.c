#include <stdio.h>
#include <stdint.h>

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

    printf("Фізичний розмір структури GnssModule: %zu байтів\n\n", sizeof(GnssModule));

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

    FILE *file = fopen("database.bin", "wb");
    if (file == NULL) {
        perror("Помилка відкриття файлу database.bin для запису");
        return 1;
    }

    size_t written = fwrite(modules, sizeof(GnssModule), count, file);
    if (written != count) {
        fprintf(stderr, "Помилка запису: записано %zu з %zu елементів.\n", written, count);
        fclose(file);
        return 1;
    }

    if (fclose(file) != 0) {
        perror("Помилка закриття файлу");
        return 1;
    }

    printf("Успішно збережено %zu записів у файл database.bin\n", written);
    return 0;
}