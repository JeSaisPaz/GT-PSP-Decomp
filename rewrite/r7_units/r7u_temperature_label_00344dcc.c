/* GT PSP EBOOT 0x00344dcc - temperature unit name (deg.C / deg.F / K). */
#include "r7_units.h"

const char *r7u_temperature_label_00344dcc(const R7UnitSettings *s)
{
    u32 v = s->temperature_unit;
    if (v == 1u)
        return r7u_str_degc_004b16f4;
    if (v == 2u)
        return r7u_str_degf_004b16e8;
    if (v == 3u || v > 2u)
        return r7u_str_ttt_004b1694;
    return r7u_str_kelvin_004b16f0;
}
