/* GT PSP EBOOT 0x000f71b4 - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f71b4(Arg0Object_31e67e *object, float fvalue2)
{
  u32 result;
  if (object->s32_4 != 0)
  {
    result = FUN_000fce70(object->s32_4, fvalue2);
    return result;
  }
  if (object->s32_0 == 0)
  {
    return 0;
  }
  result = FUN_000ff3d8(object->s32_0, fvalue2);
  return result;
}
