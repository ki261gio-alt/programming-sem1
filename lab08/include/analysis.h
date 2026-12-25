#ifndef LAB08_ANALYSIS_H
#define LAB08_ANALYSIS_H

#include <stddef.h>
#include "gnss.h"

void analysis_print_all(const GnssModule *arr, size_t count);
void analysis_filter_unreliable(const GnssModule *arr, size_t count);
void analysis_max_sats_and_avg_lon(const GnssModule *arr, size_t count);

#endif