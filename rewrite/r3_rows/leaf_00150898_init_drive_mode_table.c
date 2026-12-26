/* GT PSP EBOOT 0x00150898 - initialize the drive-mode table and its scalar rates. */
#include "r3_rows.h"

void leaf_00150898_init_drive_mode_table(void)
{
    const float kTen = r3_bits_f32(0x3E8E38E4u);
    const float kMilli = r3_bits_f32(0x3A83126Fu);
    const float kAngle = r3_bits_f32(0x3C8EFA35u);
    const float kHundred = r3_bits_f32(0x42C80000u);
    const float kThree = r3_bits_f32(0x40400000u);
    const float kOne = r3_bits_f32(0x3F800000u);
    u32 i;
    float reference;
    float diff;

    for (i = 0u; i < 6u; ++i) {
        const R3DriveModeSourceRow *src = &r3_rows_data_004da160.rows[i];
        R3DriveModeRow *row = &r3b_data_004ef34c[i];

        row->threshold_00 = gt_fpu_mul((float)((u32)src->speed0_00 * 10u), kTen);
        row->field_04 = gt_fpu_mul((float)((u32)src->speed1_01 * 10u), kTen);
        row->target_0 = gt_fpu_mul((float)((u32)src->rate2_02 * 5u), kMilli);
        row->target_1 = gt_fpu_mul((float)src->angle_03, kAngle);
        row->value_10 = gt_fpu_div((float)src->share_05, kHundred);
        row->target_2 = gt_fpu_mul((float)src->rate5_06, kMilli);
        row->target_3 = gt_fpu_mul((float)src->rate6_07, kMilli);
    }
    reference = r3b_data_004ef34c[0].target_0;
    diff = gt_fpu_sub(r3b_data_004ef34c[2].target_0, reference);
    r3_rows_data_004ef3f4.rate_0 = gt_fpu_mul((float)r3_rows_data_004da160.rate2_30, kMilli);
    r3_rows_data_004ef3f4.rate_1 = gt_fpu_mul((float)r3_rows_data_004da160.angle_31, kAngle);
    r3_rows_data_004ef3f4.rate_2 = gt_fpu_mul((float)r3_rows_data_004da160.rate2_32, kMilli);
    if (diff == 0.0f)
        r3_rows_data_004ef3f4.value_0C = 0.0f;
    else
        r3_rows_data_004ef3f4.value_0C = gt_fpu_div(kOne, diff);
    r3_rows_data_004ef3f4.copy_B8 = reference;
    r3_rows_data_004ef3f4.diff_base = r3b_data_004ef34c[0].target_1;
    r3_rows_data_004ef3f4.diffs[0] = r3b_data_004ef34c[4].target_1;
    r3_rows_data_004ef3f4.diffs[1] = r3b_data_004ef34c[2].target_1;
    r3_rows_data_004ef3f4.diffs[2] = r3b_data_004ef34c[3].target_1;
    for (i = 0u; i < 3u; ++i) {
        float prev = i == 0u ? r3_rows_data_004ef3f4.diff_base
                             : r3_rows_data_004ef3f4.diffs[(s32) (i - 1u)];

        diff = gt_fpu_sub(r3_rows_data_004ef3f4.diffs[i], prev);
        if (diff == 0.0f)
            r3_rows_data_004ef3f4.rates[i] = 0.0f;
        else
            r3_rows_data_004ef3f4.rates[i] = gt_fpu_div(kOne, gt_fpu_mul(diff, kThree));
        r3_rows_data_004ef3f4.fractions[i] = gt_fpu_div((float)i, kThree);
    }
    r3_rows_data_004ef3f4.rates[0] = kOne;
}
