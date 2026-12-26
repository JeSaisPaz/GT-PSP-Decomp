/* GT PSP EBOOT 0x000c6b30 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000c6b30_op(GenObj_t13_arg0_18b17f *arg)
{
  u32 *table_60 = arg->f_60;
  u32 *table_a0 = arg->f_a0;
  u32 *table_e0 = arg->f_e0;
  u32 *table_120 = arg->f_120;
  float *out_160 = &arg->f_160;
  float *out_164 = &arg->f_164;
  s32 count = arg->f_28;
  s32 index;
  for (index = 0; index < count; index++)
  {
    float sample_a = r2_fn_b_000f9c78(GT_LOAD_P(void, arg->f_10_ptr), index);
    float sample_b = r2_fn_a_000f9b9c(GT_LOAD_P(void, arg->f_10_ptr), index);
    r2_fn_000c6740(sample_a, arg, table_60, 1);
    r2_fn_000c6740(sample_a, arg, table_a0, 0);
    r2_fn_000c6740(sample_b, arg, table_e0, 1);
    r2_fn_000c6740(sample_b, arg, table_120, 0);
    *out_160 = sample_a;
    *out_164 = sample_b;
    table_60 += 0x108 / sizeof(*table_60);
    table_a0 += 0x108 / sizeof(*table_a0);
    table_e0 += 0x108 / sizeof(*table_e0);
    table_120 += 0x108 / sizeof(*table_120);
    out_160 += 0x108 / sizeof(*out_160);
    out_164 += 0x108 / sizeof(*out_164);
  }
  return;
}
