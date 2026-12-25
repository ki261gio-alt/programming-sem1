#include "gnss.h"
#include <stdio.h>

static void print_separator(void) {
    printf("+-----+-------+------------+------------+------------+------------+\n");
}

void gnss_print_header(void) {
    print_separator();
    printf("| Інд |  ID   | Сузір'я    |  Широта    |  Довгота   | Супутники  |\n");
    print_separator();
}

void gnss_print_footer(void) {
    print_separator();
}

void gnss_print_row(size_t index, const GnssModule *m) {
    if (m == NULL) {
        return;
    }
    printf("| %3zu | %5u | %-10s | %10.4f | %10.4f | %10u |\n",
           index, m->id, m->gnss, m->latitude, m->longitude, m->satellites);
}

void gnss_input(GnssModule *m) {
    unsigned int sat_temp = 0;

    printf("ID приймача: ");
    scanf("%u", &m->id);

    printf("Сузір'я GNSS (без пробілів, до %d симв.): ", GNSS_NAME_LEN - 1);
    scanf("%15s", m->gnss);

    printf("Широта (double): ");
    scanf("%lf", &m->latitude);

    printf("Довгота (double): ");
    scanf("%lf", &m->longitude);

    printf("Кількість видимих супутників (0-255): ");
    scanf("%u", &sat_temp);
    m->satellites = (uint8_t)sat_temp;
}