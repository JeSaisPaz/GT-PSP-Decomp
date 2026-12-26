/* GT PSP EBOOT 0x0008982c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008982c(GenObj_front_08_arg0_3732d6 *value, u32 value2, u32 value3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  GenFrame_0008982c frame;
  GenObj_front_08_0008982c_tmp *entry;
  if (value4 == '\0')
  {
    entry = gen_callee_f00c84_000d6788(value->f_4, value2);
    entry->f_198 = entry->f_198 | 1;
  }
  else
  {
    entry = gen_callee_f00c84_000d6788(value->f_4, value2);
    entry->f_198 = entry->f_198 | 2;
    frame.f_b0[0] = 0x18;
    frame.f_a8 = value3;
    frame.f_a4 = value2;
    gen_callee_35bbb8_0008f6a4(GT_LOAD_P(void, value->f_18), frame.f_b0);
  }
  return;
}
