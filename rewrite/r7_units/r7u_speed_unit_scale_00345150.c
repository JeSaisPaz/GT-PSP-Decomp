/* GT PSP EBOOT 0x00345150 - smaller speed scale (m/s to km/h or mph). */
#include "r7_units.h"

float r7u_speed_unit_scale_00345150(float speed_mps, const R7UnitSettings *s)
{
    if (s->speed_unit != 1u)
        return speed_mps * r7u_f32(0x3A83126Fu);
    return speed_mps * r7u_f32(0x3A22E4C7u);
}
