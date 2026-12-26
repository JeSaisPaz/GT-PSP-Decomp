/* GT PSP EBOOT 0x0030b0e8 - leaf helper */
#include "gen_bulk2_2c_j.h"

u32 gen_2c_j_0030b0e8(u32 value, s8 value2)
{
  GenFrame_0030b0e8 frame;
  GenObj_2c_j_0030b0e8_tmp *entry;
  u32 word;
  u32 word2;
  gen_callee_0030a0cc(frame.f_110);
  entry = gen_callee_0030aa48(frame.f_110, value);
  word = 0xb;
  if (value2 == '\0')
  {
    word = 10;
  }
  word2 = 0x15;
  if (entry != 0)
  {
    entry->f_7c = word;
    gen_callee_00309e3c(entry);
    word2 = entry->f_a8;
    gen_callee_0030aa58(entry);
  }
  gen_callee_00309df0(frame.f_110);
  return word2;
}
