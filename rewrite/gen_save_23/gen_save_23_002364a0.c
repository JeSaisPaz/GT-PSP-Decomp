/* GT PSP EBOOT 0x002364a0 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002364a0(GenObj_save_23_arg0_55a51f *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  value->f_2c = value2;
  if (GT_LOAD_P(s32, value->f_18) == 0)
  {
    return;
  }
  gen_callee_54917e_002b8bec(GT_LOAD_P(s32, value->f_18), value2);
  return;
}
