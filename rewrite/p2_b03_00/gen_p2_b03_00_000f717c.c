/* GT PSP EBOOT 0x000f717c - leaf helper */
#include "p2_b03_00.h"
float gen_p2_b03_00_000f717c(Arg0Object_31e67e *object, float fvalue2, float fvalue3, float fvalue4)
{
  float value_f;
  if (object->s32_4 != 0)
  {
    value_f = FUN_000fd0ec(object->s32_4, fvalue2, fvalue3, fvalue4);
    return value_f;
  }
  if (object->s32_0 == 0)
  {
    return 0;
  }
  value_f = FUN_000ff5b4(object->s32_0, fvalue2, fvalue3, fvalue4);
  return value_f;
}
