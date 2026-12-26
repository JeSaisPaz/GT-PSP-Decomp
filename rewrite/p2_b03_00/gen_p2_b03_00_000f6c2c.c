/* GT PSP EBOOT 0x000f6c2c - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f6c2c(Arg0Object_31e67e *object, u32 value2, void *object3, void *object4)
{
  u32 result;
  result = 0;
  if (object->s32_4 == 0)
  {
    if (object->s32_0 != 0)
    {
      result = FUN_00100970(object->s32_0, value2, gt_u32_from_ptr(object3), gt_u32_from_ptr(object4));
    }
  }
  else
  {
    result = FUN_000ff0ec(object->s32_4, value2, object3, object4);
  }
  return result;
}
