/* GT PSP EBOOT 0x0003115c - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front02_0003115c(GenObj_front02_arg0_5307c1 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  value->f_81 = value2 ^ 1;
  return;
}
