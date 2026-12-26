/* GT PSP EBOOT 0x0006d614 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_sunscale_f_0006d614(GenObj_front_06_arg0_452049 *value, u32 value2)
{
  GenObj_front_06_0006d614_tmp *entry;
  float fvalue;
  float fvalue2;
  float fvalue3;
  u64 result;
  u64 result2;
  u64 result3;
  entry = GT_LOAD_P(GenObj_front_06_0006d614_tmp, value->f_c);
  fvalue = entry->f_40;
  fvalue3 = entry->f_28;
  fvalue2 = GenAddF(entry->f_4c, entry->f_64);
  result = gen_callee_f6c8b6_0036cf28(GenAddF(entry->f_4, entry->f_1c));
  gen_callee_522738_00392b54(value2, gen_str_0049b858, (s32) result, (s32) (((u64) result) >> 0x20));
  result2 = gen_callee_f6c8b6_0036cf28(GenAddF(fvalue3, fvalue));
  gen_callee_522738_00392b54(value2, gen_str_0049b868, (s32) result2, (s32) (((u64) result2) >> 0x20));
  result3 = gen_callee_f6c8b6_0036cf28(fvalue2);
  gen_callee_522738_00392b54(value2, gen_str_0049b878, (s32) result3, (s32) (((u64) result3) >> 0x20));
  return;
}
