/* GT PSP EBOOT 0x002f3a70 - leaf helper */
#include "gen_bulk2_2c_g.h"
#include "../include/gt_fpu.h"

void gen_2c_g_002f3a70(float value_f, GenObj_2c_g_arg1_7be827 *value2, u32 value3)
{
  u32 value = gt_fpu_bits(value_f);
  u32 state;
  s32 offset;
  s32 offset2;
  state = (u32) value2->f_34;
  if (state != 0)
  {
    offset2 = 0;
    offset = 0;
    do
    {
      if ((((s32) value3) < 0) || (value3 == (*((u8 *) (GT_LOAD_P(void, value2->f_38) + offset)))))
      {
        gen_callee_002f37dc(gt_fpu_from_bits(value), GT_LOAD_P(void, value2->f_38) + offset);
        state = (u32) value2->f_34;
      }
      offset2 = offset2 + 1;
      offset = offset + 0x1c;
    }
    while (offset2 < ((s32) state));
  }
  return;
}
