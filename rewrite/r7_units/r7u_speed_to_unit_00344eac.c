/* GT PSP EBOOT 0x00344eac - convert m/s to km/h or mph. */
#include "r7_units.h"

float r7u_speed_to_unit_00344eac(float speed_mps, const R7UnitSettings *s)
{
    if (s->speed_unit == 0u)
        return speed_mps * r7u_f32(0x40666666u);
    if (s->speed_unit == 1u)
        return (speed_mps * r7u_f32(0x40666666u)) * r7u_f32(0x3F1F136Au);
    return speed_mps;
}
