/* GT PSP EBOOT 0x00344cb8 - torque unit name (kgfm / ft-lb / Nm). */
#include "r7_units.h"

const char *r7u_torque_label_00344cb8(const R7UnitSettings *s)
{
    u32 v = s->torque_unit;
    if (v == 1u)
        return r7u_str_ftlb_004b16a0;
    if (v == 2u)
        return r7u_str_nm_004b1690;
    if (v == 3u || v > 2u)
        return r7u_str_ttt_004b1694;
    return r7u_str_kgfm_004b1698;
}
