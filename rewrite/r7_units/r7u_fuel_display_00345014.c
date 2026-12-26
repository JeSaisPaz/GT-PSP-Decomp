/* GT PSP EBOOT 0x00345014 - fuel consumption display value (clamped 0..999). */
#include "r7_units.h"

s32 r7u_fuel_display_00345014(float distance, float fuel_amount, const R7UnitSettings *s)
{
    float converted = r7u_fuel_convert_00344fa0(fuel_amount, s);
    s32 result;
    float temp;

    if (s->fuel_unit == 2u || s->fuel_unit == 1u) {
        distance = distance * r7u_f32(0x3F1F136Au);
    } else if (((s32) (s->fuel_unit)) >= 3&& ((s32) (s->fuel_unit)) < 5) {
        if (distance < r7u_f32(0x3A83126Fu))
            return 999;
        temp = (converted * r7u_f32(0x49742400u)) / distance;
        if (temp >= r7u_f32(0x4479C000u))
            return 999;
        return (s32)temp;
    }
    if (distance < r7u_f32(0x3C23D70Au))
        return 0;
    if (converted < r7u_f32(0x358637BDu))
        return 999;
    temp = (distance * r7u_f32(0x3C23D70Au)) / converted;
    result = (s32)temp;
    if (temp > r7u_f32(0x4479C000u))
        result = 999;
    return result;
}
