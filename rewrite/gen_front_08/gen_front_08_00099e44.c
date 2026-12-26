/* GT PSP EBOOT 0x00099e44 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00099e44(GenObj_front_08_arg0_9f416e *value, GenObj_front_08_arg1_339e38 *value2, void *value3)
{
  s32 result;
  if (value2->f_10 == 0)
  {
    return;
  }
  gen_callee_801965_00317ebc(((void *) value) + 0x4c, value2->f_10);
  result = value->f_50;
  gen_callee_e70f80_0009b3a8(((void *) (((void *) value) + (result * 0xad8))) + 0x60, value3, 0);
  gen_callee_efb89a_00318104(((void *) value) + 0x4c, result);
  return;
}
