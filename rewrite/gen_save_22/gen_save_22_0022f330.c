/* GT PSP EBOOT 0x0022f330 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_0022f330(GenObj_save_22_arg0_3c3706 *value, u32 value2)
{
  u32 result;
  u32 result2;
  value->f_14 = 0x76c;
  value->f_17 = (s8) (value2 / 86400000);
  result = GenSrem(GenSrem(value2, 86400000), 3600000);
  value->f_18 = (s8) (GenSrem(value2, 86400000) / 3600000);
  value->f_16 = 0;
  result2 = GenSrem(result, 60000);
  value->f_19 = (s8) (result / 60000);
  value->f_1c = GenSrem(result2, 1000) * 1000;
  value->f_1a = (s8) (result2 / 1000);
  return;
}
