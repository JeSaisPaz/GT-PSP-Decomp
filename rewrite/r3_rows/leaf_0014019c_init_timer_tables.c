/* GT PSP EBOOT 0x0014019C - fill the timer and level tables shared with the entries and sectors. */
#include "r3_rows.h"

void leaf_0014019c_init_timer_tables(void)
{
  const float hundredth = r3b_bitsf(0x3C23D70Au);
  u32 index;
  for (index = 0u; index < 6u; ++index)
  {
    r3_rows_data_004eeaf0[index] = 0u;
    r3_rows_data_004eeae8[index] = 10u;
    r3_rows_data_004eeae0[index] = 1u;
  }

  r3_fn_0014b158();
  r3_fn_00140304();
  for (index = 0u; index < 11u; ++index)
  {
    u32 high = 50u + (10u * index);
    u32 low = 44u + (7u * index);
    float third = gt_fpu_mul(gt_fpu_cvt_s_w((s32) (high - 40u)), hundredth);
    float second = gt_fpu_mul(gt_fpu_cvt_s_w((s32) high), hundredth);
    float first = gt_fpu_mul(gt_fpu_cvt_s_w((s32) low), hundredth);
    r3_rows_table_004eeb8c[index] = third;
    r3_rows_table_004eebbc[index] = second;
    r3_rows_table_004eeb2c[index] = first;
    r3_rows_table_004eeb5c[index] = first;
  }

  r3_rows_data_004eeaf8 = 0u;
  for (index = 0u; index < 11u; ++index)
    r3_rows_data_004eeafc[index] = gt_fpu_div(gt_fpu_cvt_s_w((s32) index), 10.0f);

}


