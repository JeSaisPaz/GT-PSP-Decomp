/* GT PSP EBOOT 0x002cb190 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_002cb190(s32 value, s32 value2)
{
  u32 state;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      state = gen_data_005731c0 + 1;
      gen_data_005731c4 = ((u32) (state < gen_data_005731c0)) + gen_data_005731c4;
      gen_data_005731c0 = state;
      if ((state == 1) && (gen_data_005731c4 == 0))
      {
        FUN_004395a8(gen_arru32_00573204);
      }
      state = gen_data_005731b8 + 1;
      gen_data_005731bc = ((u32) (state < gen_data_005731b8)) + gen_data_005731bc;
      gen_data_005731b8 = state;
      if ((state == 1) && (gen_data_005731bc == 0))
      {
        FUN_004395d8(gen_arru32_005731d0);
        return;
      }
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    state = gen_data_005731b8 - 1;
    gen_data_005731bc = (((u32) (state < gen_data_005731b8)) + gen_data_005731bc) + (-1);
    gen_data_005731b8 = state;
    if ((state == 0) && (gen_data_005731bc == 0))
    {
      FUN_00439628(gen_arru32_005731d0);
    }
    state = gen_data_005731c0 - 1;
    gen_data_005731c4 = (((u32) (state < gen_data_005731c0)) + gen_data_005731c4) + (-1);
    gen_data_005731c0 = state;
    if ((state == 0) && (gen_data_005731c4 == 0))
    {
      FUN_00439638(gen_arru32_00573204);
      return;
    }
  }
  return;
}
