/* GT PSP EBOOT 0x00153b30 - leaf helper */
#include "r3_gen_rows.h"
#include "../include/gt_fpu.h"

void gen_r3_rows_00153b30(GenObj_r3_rows_arg0_4d090f *value)
{
  u8 state;
  GenObj_r3_rows_00153b30_tmp *entry;
  GenObj_r3_rows_00153b30_tmp2 *entry2;
  u32 result;
  entry = GT_LOAD_P(GenObj_r3_rows_00153b30_tmp, value->f_c);
  state = entry->f_140f;
  entry2 = GT_LOAD_P(GenObj_r3_rows_00153b30_tmp2, value->f_8);
  if (state == 2)
  {
    result = gt_fpu_bits(gen_callee_00153ad4(*((float *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x8)))) + 0x6c4)), value));
    entry2->f_610 = result;
  }
  else
    if (state < 3)
  {
    if ((state == 1) && (entry->f_1414 <= entry2->f_6c4))
    {
      entry2->f_60e = 1;
      entry2->f_610 = 0x3f800000;
    }
  }
  else
    if (state == 6)
  {
    if (entry->f_1414 <= entry2->f_6c4)
    {
      entry2->f_60e = 1;
      entry2->f_610 = 0x3e1d89d9;
    }
  }
  else
    if (state == 8)
  {
    if (entry->f_1414 <= entry2->f_6c4)
    {
      entry2->f_60e = 2;
    }
    else
      if (entry->f_1410 <= entry2->f_6c4)
    {
      entry2->f_60e = 1;
      entry2->f_610 = 0x3f800000;
    }
  }
  return;
}
