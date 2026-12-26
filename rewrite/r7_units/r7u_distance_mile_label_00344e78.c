/* GT PSP EBOOT 0x00344e78 - distance unit name (m / miles). */
#include "r7_units.h"

const char *r7u_distance_mile_label_00344e78(const R7UnitSettings *s)
{
    switch (s->speed_unit) {
    case 0:
        return r7u_str_m_004b1710;
    case 1:
        return r7u_str_miles_004b16fc;
    default:
        return r7u_str_ddd_004b1704;
    }
}
