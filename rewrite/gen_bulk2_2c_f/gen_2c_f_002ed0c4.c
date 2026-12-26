/* GT PSP EBOOT 0x002ed0c4 - leaf helper */
#include "gen_bulk2_2c_f.h"
#include "../include/gt_fpu.h"

void gen_2c_f_002ed0c4(float value_f, GenObj_2c_f_arg1_1a8390 *value2, u32 value3)
{
  u32 value = gt_fpu_bits(value_f);
  GenFrame_002ed0c4 frame;
  GenObj_2c_f_002ed0c4_ptr *entry;
  s32 offset;
  entry = (void *) GT_LOAD_P(void, value2->f_4_ptr);
  if (entry == GT_LOAD_P(void, value2->f_8))
  {
    frame.f_20 = value3;
    frame.f_1c = value;
    gen_callee_0043abd8(value2, entry, &frame.f_20);
  }
  else
  {
    offset = 0;
    if (entry != 0)
    {
      entry->f_0 = value3;
      entry->f_4 = value;
      offset = value2->f_4;
    }
    value2->f_4 = offset + 8;
  }
  return;
}
