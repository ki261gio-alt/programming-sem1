#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#endif

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define SQUARE_BAD(x) x * x
#define SQUARE(x) ((x) * (x))

#define DEG_TO_RAD_BAD(d) d * M_PI / 180.0
#define DEG_TO_RAD(d) ((d) * M_PI / 180.0)

static inline int square_i(int x) {
    return x * x;
}

static inline double deg_to_rad_i(double d) {
    return d * M_PI / 180.0;
}

static int next_value(void) {
    static int counter = 0;
    return ++counter;
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    printf("SQUARE_BAD(2 + 3) = %d (очікувалося 25, але вийшло 2+3*2+3=11)\n", SQUARE_BAD(2 + 3));
    printf("SQUARE(2 + 3)     = %d\n\n", SQUARE(2 + 3));

    printf("SQUARE(next_value())   = %d (викликано двічі!)\n", SQUARE(next_value()));
    printf("square_i(next_value()) = %d (викликано один раз)\n\n", square_i(next_value()));

    printf("DEG_TO_RAD_BAD(45 + 45) = %.4f (помилка пріоритету)\n", DEG_TO_RAD_BAD(45 + 45));
    printf("DEG_TO_RAD(45 + 45)     = %.4f\n", DEG_TO_RAD(45 + 45));
    printf("deg_to_rad_i(45 + 45)   = %.4f\n", deg_to_rad_i(45 + 45));

    return 0;
}