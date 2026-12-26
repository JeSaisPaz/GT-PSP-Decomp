/* GT PSP EBOOT 0x00344e10 - distance unit name (km / miles). */
#include "r7_units.h"

const char *r7u_distance_km_label_00344e10(const R7UnitSettings *s)
{
    switch (s->speed_unit) {
    case 0:
        return r7u_str_km_004b1708;
    case 1:
        return r7u_str_miles_004b16fc;
    default:
        return r7u_str_ddd_004b1704;
    }
}
