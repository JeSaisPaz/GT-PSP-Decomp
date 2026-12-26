/* GT PSP EBOOT 0x0014A9B4 - wheel mix with zero flag and zero y. */
#include "r3_rows.h"

float leaf_0014a9b4_wheel_mix(R3CarSpec *spec, u32 index, float x)
{
    return r3_fn_0014a87c(spec, index, 0u, x, 0.0f);
}
