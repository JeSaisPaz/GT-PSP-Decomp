/* GT PSP EBOOT 0x00310dac - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_00310dac(u32 value, GenObj_2c_k_arg1_01af2f *value2, u32 value3)
{
  s32 state;
  u32 offset;
  (void) value;
  state = gen_callee_003786bc(value2, gen_str_004b0c04, 6);
  if ((state == 0) && ((offset = 6, 6 < value3)))
  {
    do
    {
      offset = offset + 1;
      if ((((s32) value2->f_6) - 0x61U) < 0x1a)
      {
        value2->f_6 = value2->f_6 + (-0x20);
      }
      value2 = ((void *) value2) + 1;
    }
    while (value3 != offset);
  }
  return;
}
