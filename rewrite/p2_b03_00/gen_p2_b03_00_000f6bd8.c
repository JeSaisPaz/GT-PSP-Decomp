/* GT PSP EBOOT 0x000f6bd8 - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f6bd8(Arg0Object_31e67e *object, u32 value2, void *object3, void *object4)
{
  u32 result;
  result = 0;
  if (object->s32_4 == 0)
  {
    if (object->s32_0 != 0)
    {
      result = FUN_00101500(object->s32_0, value2, object3, object4);
    }
  }
  else
  {
    result = FUN_000ff208(object->s32_4, value2, object3, object4);
  }
  return result;
}
