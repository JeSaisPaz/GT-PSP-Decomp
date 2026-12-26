/* GT PSP EBOOT 0x0030b780 - leaf helper */
#include "gen_bulk2_2c_j.h"

s32 gen_2c_j_0030b780(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0030b780 frame;
  GenObj_2c_j_0030b780_tmp *entry;
  s32 word;
  gen_callee_0030a0cc(frame.f_120);
  entry = gen_callee_0030aa48(frame.f_120, value);
  word = -1;
  if (entry != 0)
  {
    entry->f_7c = value4;
    entry->f_98 = value2;
    entry->f_9c = value3;
    gen_callee_00309e3c(entry);
    word = entry->f_b8;
    if (entry->f_a8 != 0)
    {
      word = -entry->f_a8;
    }
    gen_callee_0030aa58(entry);
  }
  gen_callee_00309df0(frame.f_120);
  return word;
}
