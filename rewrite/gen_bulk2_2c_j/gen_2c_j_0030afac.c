/* GT PSP EBOOT 0x0030afac - leaf helper */
#include "gen_bulk2_2c_j.h"

u32 gen_2c_j_0030afac(u32 value, u32 value2)
{
  GenFrame_0030afac frame;
  GenObj_2c_j_0030afac_tmp *entry;
  s32 state;
  u32 word;
  word = 4;
  gen_callee_0030a0cc(frame.f_210);
  gen_callee_0030a0cc(frame.f_118);
  entry = gen_callee_0030aa48(frame.f_210, value);
  if (entry != 0)
  {
    state = gen_callee2_0030aa48(frame.f_118, value2);
    if (state != 0)
    {
      entry->f_7c = 7;
      entry->f_a0 = state;
      gen_callee_00309e3c(entry);
      word = entry->f_a8;
      gen_callee2_0030aa58(state);
    }
    gen_callee_0030aa58(entry);
  }
  gen_callee_00309df0(frame.f_118);
  gen_callee_00309df0(frame.f_210);
  return word;
}
