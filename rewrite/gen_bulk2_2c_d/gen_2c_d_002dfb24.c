/* GT PSP EBOOT 0x002dfb24 - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002dfb24(GenObj_2c_d_arg0_7c1205 *value, GenObj_2c_d_arg1_9266ff *value2)
{
  GenFrame_002dfb24 frame;
  u32 state;
  GenObj_2c_d_002dfb24_tmp2 *entry;
  u32 state2;
  s32 state3;
  state3 = value2->f_4;
  state = value->f_c;
  if (state3 == 0)
  {
    state2 = state & 0xfffffffb;
  }
  else
  {
    state2 = state | 4;
  }
  if (state != state2)
  {
    value->f_c = state2;
    entry = 0;
    if ((-1) < GT_LOAD_P(GenObj_2c_d_002dfb24_tmp2, value->f_18)->f_8)
    {
      entry = GT_LOAD_P(GenObj_2c_d_002dfb24_tmp2, value->f_18);
    }
    while (entry != 0)
    {
      frame.f_50 = 0x15;
      frame.f_4c = state3;
      gen_callee_002e45e8((s32) entry->f_1a, &frame.f_50);
      entry = GT_LOAD_P(GenObj_2c_d_002dfb24_tmp2, entry->f_4);
      if (entry->f_8 < 0)
      {
        entry = 0;
      }
    }

  }
  return;
}
