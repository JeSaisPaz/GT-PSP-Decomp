/* GT PSP EBOOT 0x00344fa0 - convert fuel consumption by unit selector. */
#include "r7_units.h"

float r7u_fuel_convert_00344fa0(float value, const R7UnitSettings *s)
{
    switch (s->fuel_unit) {
    case 1:
        return value * r7u_f32(0x3E874251u);
    case 2:
        return value * r7u_f32(0x3E61413Bu);
    case 3:
    case 4:
        return r7u_f32(0x42C80000u) / value;
    default:
        return value;
    }
}
