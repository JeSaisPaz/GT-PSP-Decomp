/* GT PSP EBOOT 0x002312f4 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002312f4(GenObj_save_23_arg0_6216ce *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  s32 state;
  state = value->f_18;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8ec8);
  }
  gen_callee_17a6c3_002364a0(state, value2);
  return;
}
