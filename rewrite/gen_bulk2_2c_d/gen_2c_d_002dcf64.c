/* GT PSP EBOOT 0x002dcf64 - leaf helper */
#include "gen_bulk2_2c_d.h"
#include "../include/gt_fpu.h"

void gen_2c_d_002dcf64(float value_f, u32 *object2, s32 value3, u32 value4)
{
  u32 value = gt_fpu_bits(value_f);
  if (0 < value3)
  {
    do
    {
      value3 = value3 + (-1);
      gen_callee_002dceb0(gt_fpu_from_bits(value), *object2, value4, 0);
      object2 = object2 + 1;
    }
    while (value3 != 0);
  }
  return;
}
