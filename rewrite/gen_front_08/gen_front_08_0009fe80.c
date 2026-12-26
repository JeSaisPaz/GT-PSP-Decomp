/* GT PSP EBOOT 0x0009fe80 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009fe80(GenObj_front_08_arg0_6216ce *value, u32 value2)
{
  GenObj_front_08_0009fe80_tmp *entry;
  u32 word;
  word = 0;
  if (value->f_18 != 0)
  {
    entry = gen_callee_78244c_00138780(value->f_18, value2);
    word = ((u32) ((s32) entry->f_2f)) >> 0x1f;
  }
  return word;
}
