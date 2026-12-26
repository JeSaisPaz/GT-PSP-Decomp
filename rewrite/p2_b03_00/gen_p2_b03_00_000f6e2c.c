/* GT PSP EBOOT 0x000f6e2c - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f6e2c(Arg0Object_31e67e *object, u32 value2)
{
  u32 result;
  if (object->s32_4 != 0)
  {
    result = FUN_000fcde8(object->s32_4, value2);
    return result;
  }
  if (object->s32_0 == 0)
  {
    return 0;
  }
  result = FUN_000ff350(object->s32_0, value2);
  return result;
}
