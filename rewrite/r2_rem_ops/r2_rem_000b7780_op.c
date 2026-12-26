/* GT PSP EBOOT 0x000b7780 - piecewise speed-to-factor interpolation */
#include "r2_rem_ops.h"
float r2_rem_000b7780_op(float value, R2RemLerpInput *input)
{
    u32 locked;
    float upper = input->high_90;
    float lower = input->low_88;
    float middle = input->mid_8c;
    if ((r2_data_004df088 == 0) && (locked = r2_ext_0036041c(&r2_data_004df088), locked != 0)) {
        r2_data_004df0a0 = 0.0f;
        r2_ext_00360494(&r2_data_004df088);
    }
    if ((r2_data_004df080 == 0) && (locked = r2_ext_0036041c(&r2_data_004df080), locked != 0)) {
        r2_data_004df09c = 27.777779f;
        r2_ext_00360494(&r2_data_004df080);
    }
    if ((r2_data_004df078 == 0) && (locked = r2_ext_0036041c(&r2_data_004df078), locked != 0)) {
        r2_data_004df098 = 55.555557f;
        r2_ext_00360494(&r2_data_004df078);
    }
    if (r2_data_004df0a0 < value) {
        if (value <= r2_data_004df09c) {
            lower = lower + (value - r2_data_004df0a0) * (middle - lower) *
                    (1.0f / (r2_data_004df09c - r2_data_004df0a0));
        } else {
            lower = upper;
            if (value <= 125.00001f) {
                lower = middle + (value - r2_data_004df09c) * (upper - middle) *
                        (1.0f / (r2_data_004df098 - r2_data_004df09c));
            }
        }
    }
    return lower;
}
