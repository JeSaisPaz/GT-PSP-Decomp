/* GT PSP EBOOT 0x00031168 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front02_00031168(GenObj_front02_arg0_29616b *value, GenObj_front02_arg1_21c4f6 *value2)
{
  u8 word;
  u8 word2;
  gen_callee_0020b560(value, value2);
  if (value2 != 0)
  {
    word = value2->f_80;
    word2 = value2->f_81;
    value->f_84 = value2->f_84;
    value->f_80 = word;
    value->f_81 = word2;
    value->f_78 = 0;
  }
  return;
}
