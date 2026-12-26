/* GT PSP EBOOT 0x00145730 - interpolate two sample outputs and clamp extrema. */
#include "r3_rows.h"

void leaf_00145730_interp_extrema(s32 count, const s16 *in, s16 *a_out, s16 *b_out)
{
    s32 i;
    s32 sample;

    b_out[1] = (s16)(((s32)in[1] * 19) / 16);
    if (count > 1) {
        for (i = 1; i < count; ++i) {
            a_out[i] = (s16)(((s32)in[i] * 3 + (s32)in[i + 1] * 2) / 5);
            b_out[i + 1] = (s16)(((s32)in[i] * 2 + (s32)in[i + 1] * 3) / 5);
        }
    }
    a_out[count] = (s16)(((s32)in[count] * 13) / 16);
    if (count > 0) {
        for (i = 1; i <= count; ++i) {
            sample = in[i];
            if (sample < (s32)a_out[i])
                a_out[i] = (s16)sample;
            if ((s32)b_out[i] < sample)
                b_out[i] = (s16)sample;
        }
    }
    a_out[0] = (s16)(((s32)in[0] * 13) / 16);
    b_out[0] = (s16)(((s32)in[0] * 19) / 16);
}
