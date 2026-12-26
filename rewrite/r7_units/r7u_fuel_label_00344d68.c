/* GT PSP EBOOT 0x00344d68 - fuel consumption unit name. */
#include "r7_units.h"

const char *r7u_fuel_label_00344d68(const R7UnitSettings *s)
{
    u32 v = s->fuel_unit;
    if (v == 0u)
        return r7u_str_kml_004b16d4;
    if (v == 1u || v == 2u)
        return r7u_str_mpg_004b16dc;
    if (v == 3u)
        return r7u_str_l100km_004b16e0;
    if (v == 4u)
        return r7u_str_l100km_sp_004b16c4;
    return r7u_str_ggg_004b16d0;
}
