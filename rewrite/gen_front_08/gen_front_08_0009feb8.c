/* GT PSP EBOOT 0x0009feb8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009feb8(GenObj_front_08_arg0_6216ce *value, u32 value2)
{
  GenObj_front_08_0009feb8_tmp *entry;
  u8 word;
  word = 0;
  if (value->f_18 != 0)
  {
    entry = gen_callee_c7bf37_00151300(value->f_18, value2);
    word = entry->f_10c != '\0';
  }
  return (u8) (word);
}
