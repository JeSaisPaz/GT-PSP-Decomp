/* GT PSP EBOOT 0x00344cfc - engine speed unit name (rpm / tr/min / G/min / U/min). */
#include "r7_units.h"

const char *r7u_engine_label_00344cfc(const R7UnitSettings *s)
{
    u32 v = s->engine_unit;
    if (v == 1u)
        return r7u_str_trmin_004b16b4;
    if (((s32) v) < 2) {
        if (v == 0u)
            return r7u_str_rpm_004b16b0;
    } else {
        if (v == 2u)
            return r7u_str_gmin_004b16bc;
        if (v == 3u)
            return r7u_str_umin_004b16a8;
    }
    return r7u_str_ttt_004b1694;
}
