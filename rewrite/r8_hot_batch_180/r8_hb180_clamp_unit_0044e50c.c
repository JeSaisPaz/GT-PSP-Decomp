/* GT PSP EBOOT 0x0044e50c - clamps a float to [-1, 1] and calls 0x00345d98 */
#include "r8_hot_batch_180.h"

float r8_hb180_clamp_unit_0044e50c(float value)
{
    if (value < -1.0f)
        value = -1.0f;
    else if (1.0f < value)
        value = 1.0f;
    return r8_ext_00345d98(value);
}
