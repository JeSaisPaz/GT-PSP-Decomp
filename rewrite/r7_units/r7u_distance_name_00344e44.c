/* GT PSP EBOOT 0x00344e44 - distance unit name (m / ft). */
#include "r7_units.h"

const char *r7u_distance_name_00344e44(const R7UnitSettings *s)
{
    switch (s->speed_unit) {
    case 0:
        return r7u_str_m_004b1710;
    case 1:
        return r7u_str_ft_004b170c;
    default:
        return r7u_str_ddd_004b1704;
    }
}
