/* GT PSP EBOOT 0x002d4f88 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d4f88(GenObj_2c_retry_arg0_31e67e *object, s32 *object2, s32 value3)
{
  s32 offset;
  if ((object->f_0 == 0) || (object2 == 0))
  {
    offset = object->f_4;
  }
  else
  {
    offset = object->f_0 + object->f_4;
    *object2 = offset;
    gen_callee_2071d7_00332018(offset, 0, value3);
    offset = object->f_4;
  }
  object->f_4 = offset + value3;
  return;
}
