/* GT PSP EBOOT 0x002f9484 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002f9484(GenObj_2c_retry_arg0_8cadeb *object, void *value2)
{
  s32 offset;
  s32 offset2;
  s32 offset3;
  gen_callee_e31742_00441d0c(value2, object);
  offset = object->f_0;
  if ((offset != 0) && (0 < ((s32) (((u32) object->f_4) * ((u32) object->f_6)))))
  {
    offset3 = 0;
    offset2 = 0;
    while (1)
    {
      gen_callee_10f3f5_0034e730(offset2 + offset);
      offset3 = offset3 + 1;
      offset2 = offset2 + 0x1c;
      if (((s32) (((u32) object->f_4) * ((u32) object->f_6))) <= offset3)
        break;
      offset = object->f_0;
    }

  }
  return;
}
