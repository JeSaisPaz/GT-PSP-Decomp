/* GT PSP EBOOT 0x0001d558 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_0001d558(s32 *object, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  GenFrame_0001d558 frame;
  s32 state;
  if (value3 == '\0')
  {
    state = *object;
    if (state == 0)
    {
      gen_callee_00257b7c(gen_str_00495660);
    }
    GT_STORE_P(frame.f_20 , gen_tbl_004ba7e0);
    frame.f_1c = value2;
    gen_callee_002957d0(state, &frame.f_20);
  }
  else
  {
    state = *object;
    if (state == 0)
    {
      gen_callee_00257b7c(gen_str_00495660);
    }
    GT_STORE_P(frame.f_18 , gen_tbl_004ba7b0);
    frame.f_14 = value2;
    gen_callee_002957d0(state, &frame.f_18);
  }
  return;
}
