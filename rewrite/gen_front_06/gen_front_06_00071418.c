/* GT PSP EBOOT 0x00071418 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_front_06_00071418_tmp *gen_front_06_00071418(u32 value, u32 value2, u32 value3, u32 value4, void *value5)
{
  GenObj_front_06_00071418_tmp *entry;
  s32 state;
  s32 state2;
  s32 state3;
  u32 word;
  (void) value;
  entry = gen_callee_e0eac2_000669a0(value2, 3);
  if (entry != 0)
  {
    state = gen_callee_02250e_003778c4(value5, gen_str_0049bf70);
    entry->f_10 = (((entry->f_10 & 0xfffffff8) | (value3 & 1)) | ((value4 & 1) << 1)) | (((u32) (state == 0)) << 2);
    state2 = gen_callee_02250e_003778c4(value5, gen_str_0049bf78);
    state3 = gen_callee_02250e_003778c4(value5, gen_arru8_0049bf80);
    word = 0x80;
    if ((((value3 & 0xff) != 0) && ((word = 0x92, state2 != 0))) && ((word = 0x89, state3 == 0)))
    {
      word = 0x10080;
    }
    if ((value4 & 0xff) != 0)
    {
      word = word | 9;
    }
    if ((state == 0) != 0)
    {
      word = word | 8;
    }
    entry->f_c = word;
  }
  return entry;
}
