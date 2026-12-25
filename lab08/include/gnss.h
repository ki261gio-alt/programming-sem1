    #ifndef LAB08_GNSS_H
    #define LAB08_GNSS_H

    #include <stdint.h>
    #include "config.h"

    #ifndef M_PI
    #define M_PI 3.14159265358979323846
    #endif

    #define DEG_TO_RAD(d) ((d) * M_PI / 180.0)

    static inline double deg_to_rad_i(double d) {
        return d * M_PI / 180.0;
    }

    typedef struct {
        double latitude;             
        double longitude;          
        uint32_t id;               
        char gnss[GNSS_NAME_LEN];   
        uint8_t satellites;          
    } GnssModule;

    void gnss_print_header(void);
    void gnss_print_footer(void);
    void gnss_print_row(size_t index, const GnssModule *m);
    void gnss_input(GnssModule *m);

    #endif 