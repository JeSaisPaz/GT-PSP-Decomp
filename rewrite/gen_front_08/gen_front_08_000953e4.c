/* GT PSP EBOOT 0x000953e4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_000953e4(GenObj_front_08_arg0_8c1e43 *value, u32 value2)
{
  GenObj_front_08_000953e4_tmp *entry;
  u32 word;
  entry = gen_callee_3ab029_000f4d58(value->f_c, value2);
  word = 0;
  if (entry != 0)
  {
    word = entry->f_10;
  }
  return word;
}
