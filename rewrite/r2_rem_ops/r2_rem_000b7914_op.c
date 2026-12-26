/* GT PSP EBOOT 0x000b7914 - clamp difference-limited rate to [0, 1] */
#include "r2_rem_ops.h"
float r2_rem_000b7914_op(float a, float b, float rate, float gain)
{
    u32 locked;
    float difference = a - b;
    float limit;
    float clipped = difference;
    float value;
    if ((r2_data_004df058 == 0) && (locked = r2_ext_0036041c(&r2_data_004df058), locked != 0)) {
        r2_data_004df0a4 = 2.777778f;
        r2_ext_00360494(&r2_data_004df058);
    }
    limit = r2_data_004df0a4;
    if (difference < -limit) {
        clipped = -limit;
    } else if (limit < difference) {
        clipped = limit;
    }
    value = clipped * gain + rate;
    if (1.0f < value) {
        value = 1.0f;
    } else if (value < 0.0f) {
        value = 0.0f;
    }
    return value;
}
