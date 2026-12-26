/* GT PSP EBOOT 0x00061b98 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00061b98(GenObj_front_06_arg0_bbc4e9 *object, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8)
{
  s32 offset;
  GenObj_front_06_00061b98_tmp2 *entry;
  s32 offset2;
  u32 result;
  if (value3 == 0)
  {
    entry = GT_LOAD_P(GenObj_front_06_00061b98_tmp2, object->f_0);
    value3 = entry->f_68;
  }
  else
  {
    entry = GT_LOAD_P(GenObj_front_06_00061b98_tmp2, object->f_0);
  }
  if (value4 == 0)
  {
    value4 = entry->f_6c;
  }
  if (value5 == 0)
  {
    value5 = entry->f_70;
  }
  if (value6 == 0)
  {
    value6 = entry->f_74;
  }
  if (value7 == 0)
  {
    value7 = entry->f_88;
  }
  value4 = value4 * value2;
  offset2 = entry->f_78;
  result = entry->f_84;
  offset = entry->f_7c * value2;
  gen_callee_f0675e_000606e4(object, value2, value4, value5, offset, entry->f_80);
  gen_callee_ec1525_000619d0(object, value2, value6, result);
  gen_callee_8976df_0005f5cc(object, value3 - value4, offset2 - offset);
  gen_callee_f65d74_0005f8a8(object, value7);
  gen_callee_c8f494_000d48a8(GT_LOAD_P(GenObj_front_06_00061b98_tmp2, object->f_0)->f_5ac, value3 - value4, value4, value5, value6, value7, value2);
  if (value8 < 0)
  {
    return;
  }
  gen_callee_ca84e5_0005a498(object, value8);
  return;
}
