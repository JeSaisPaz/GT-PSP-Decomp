/* GT PSP EBOOT 0x0030b1f4 - leaf helper */
#include "gen_bulk2_2c_j.h"

u32 gen_2c_j_0030b1f4(u32 value)
{
  GenFrame_0030b1f4 frame;
  GenObj_2c_j_0030b1f4_tmp *entry;
  u32 word;
  gen_callee_0030a0cc(frame.f_110);
  entry = gen_callee_0030aa48(frame.f_110, value);
  word = 0x15;
  if (entry != 0)
  {
    entry->f_7c = 6;
    gen_callee_00309e3c(entry);
    word = entry->f_a8;
    gen_callee_0030aa58(entry);
  }
  gen_callee_00309df0(frame.f_110);
  return word;
}
