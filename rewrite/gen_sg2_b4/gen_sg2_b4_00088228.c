/* GT PSP EBOOT 0x00088228 - leaf helper */
#include "gen_sg2_b4.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_sg2_b4_00088228(GenObj_sg2_b4_arg0_b191bc *value, u32 value2, u32 value3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  GenObj_sg2_b4_00088228_tmp *entry;
  gen_callee_f5d6c6_000cc8e0(value2, value3, 1);
  if (((value->f_1c == 1) && ((entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b4_00088228_tmp, value->f_4)->f_618_ptr1), value4 != '\0'))) && (value3 < entry->f_230))
  {
    gen_callee_85ffe3_000ce594(entry, value3, 0);
    return;
  }
  return;
}
