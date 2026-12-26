/* GT PSP EBOOT 0x00059f24 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_00059f24(GenObj_front_04_arg0_091218 *value, u32 value2, u32 value3, void *value4, u32 value5, u32 value6_word)
{
  u8 value6 = (u8) value6_word;
  GenObj_front_04_00059f24_tmp *entry;
  s32 state;
  entry = gen_callee_2e1beb_00092cd8(((void *) value) + 0x5bc, value4, value2, value5, value6);
  if (entry != 0)
  {
    entry->f_4 = value3;
    gen_callee_4f2c19_000f5480(value->f_5b4, entry, value2, value5);
    state = gen_callee_318629_0009317c(value4);
    if (state != 0)
    {
      gen_callee_43c5cb_000f4924(entry);
    }
    entry->f_50 = value6;
  }
  return;
}
