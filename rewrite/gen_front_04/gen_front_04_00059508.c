/* GT PSP EBOOT 0x00059508 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_00059508(GenObj_front_04_arg0_3c0243 *value, s32 value2)
{
  value->f_1c = value2;
  if (value2 == (-1))
  {
    value->f_4c = 3;
    return;
  }
  value->f_4c = 1;
  return;
}
