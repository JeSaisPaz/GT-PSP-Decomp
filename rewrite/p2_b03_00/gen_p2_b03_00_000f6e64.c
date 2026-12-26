/* GT PSP EBOOT 0x000f6e64 - leaf helper */
#include "p2_b03_00.h"
float gen_p2_b03_00_000f6e64(Arg0Object_31e67e *object, u32 value2, u32 value3)
{
  float value_f;
  if (object->s32_4 != 0)
  {
    value_f = FUN_000fce14(object->s32_4, value2, value3);
    return value_f;
  }
  if (object->s32_0 == 0)
  {
    return 0;
  }
  value_f = FUN_000ff37c(object->s32_0, value2, value3);
  return value_f;
}
