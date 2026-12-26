/* GT PSP EBOOT 0x000f6b84 - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f6b84(Arg0Object_31e67e *object, u32 value2, void *object3)
{
  u32 result;
  result = 0;
  if (object->s32_4 == 0)
  {
    if (object->s32_0 != 0)
    {
      result = FUN_00100a04(object->s32_0, value2, object3);
    }
  }
  else
  {
    result = FUN_000fe554(object->s32_4, value2, object3);
  }
  return result;
}
