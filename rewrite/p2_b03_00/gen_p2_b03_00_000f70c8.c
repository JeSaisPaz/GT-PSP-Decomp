/* GT PSP EBOOT 0x000f70c8 - leaf helper */
#include "p2_b03_00.h"
float gen_p2_b03_00_000f70c8(Arg0Object_31e67e *object, float fvalue2)
{
  float value_f;
  if (object->s32_4 != 0)
  {
    value_f = FUN_000fd03c(object->s32_4, fvalue2);
    return value_f;
  }
  if (object->s32_0 == 0)
  {
    return 0;
  }
  value_f = FUN_000ff504(object->s32_0, fvalue2);
  return value_f;
}
