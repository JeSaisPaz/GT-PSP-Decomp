/* GT PSP EBOOT 0x0030b164 - leaf helper */
#include "gen_bulk2_2c_j.h"

u32 gen_2c_j_0030b164(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0030b164 frame;
  GenObj_2c_j_0030b164_tmp *entry;
  u32 word;
  (void) value2;
  gen_callee_0030a0cc(frame.f_120);
  entry = gen_callee_0030aa48(frame.f_120, value);
  word = 0x15;
  if (entry != 0)
  {
    entry->f_7c = 5;
    entry->f_b8 = value3;
    entry->f_bc = value4;
    gen_callee_00309e3c(entry);
    word = entry->f_a8;
    gen_callee_0030aa58(entry);
  }
  gen_callee_00309df0(frame.f_120);
  return word;
}
