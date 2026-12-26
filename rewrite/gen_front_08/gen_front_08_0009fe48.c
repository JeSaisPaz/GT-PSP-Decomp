/* GT PSP EBOOT 0x0009fe48 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009fe48(GenObj_front_08_arg0_6216ce *value, u32 value2)
{
  GenObj_front_08_0009fe48_tmp *entry;
  u8 word;
  word = 0;
  if (value->f_18 != 0)
  {
    entry = gen_callee_78244c_00138780(value->f_18, value2);
    word = entry->f_2f & 1;
  }
  return (u8) (word);
}
