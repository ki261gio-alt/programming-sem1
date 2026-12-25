#include "analysis.h"
#include "config.h"
#include <stdio.h>

static double calc_avg_latitude(const GnssModule *arr, size_t count) {
    double sum = 0.0;
    for (size_t i = 0; i < count; i++) {
        sum += arr[i].latitude;
    }
    return (count > 0) ? (sum / (double)count) : 0.0;
}

void analysis_print_all(const GnssModule *arr, size_t count) {
    printf("\n=== ВСІ НАВІГАЦІЙНІ МОДУЛІ (%zu) ===\n", count);
    gnss_print_header();
    for (size_t i = 0; i < count; i++) {
        gnss_print_row(i, &arr[i]);
    }
    gnss_print_footer();
}

void analysis_filter_unreliable(const GnssModule *arr, size_t count) {
    size_t unreliable = 0;
    printf("\n=== НЕНАДІЙНИЙ СИГНАЛ (менше %d супутників) ===\n", MIN_SATS);
    gnss_print_header();
    for (size_t i = 0; i < count; i++) {
        if (arr[i].satellites < MIN_SATS) {
            gnss_print_row(i, &arr[i]);
            unreliable++;
        }
    }
    gnss_print_footer();
    printf("Кількість модулів із ненадійним сигналом: %zu\n", unreliable);
    printf("Середня широта (по всіх модулях): %.4f град. (%.4f рад)\n",
           calc_avg_latitude(arr, count),
           deg_to_rad_i(calc_avg_latitude(arr, count)));
}

void analysis_max_sats_and_avg_lon(const GnssModule *arr, size_t count) {
    if (count == 0) {
        printf("База порожня.\n");
        return;
    }

    size_t max_idx = 0;
    double sum_lon = 0.0;
    for (size_t i = 0; i < count; i++) {
        sum_lon += arr[i].longitude;
        if (arr[i].satellites > arr[max_idx].satellites) {
            max_idx = i;
        }
    }

    printf("\n=== ДОДАТКОВИЙ АНАЛІЗ (Варіант 6) ===\n");
    printf("Модуль із максимальною кількістю супутників:\n");
    gnss_print_header();
    gnss_print_row(max_idx, &arr[max_idx]);
    gnss_print_footer();
    printf("Середня довгота (по всіх модулях): %.4f град.\n",
           sum_lon / (double)count);
}