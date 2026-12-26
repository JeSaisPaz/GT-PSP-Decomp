/* GT PSP EBOOT 0x000f6ce8 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f6ce8(Arg0Object_31e67e *object, void *object2, void *object3, u32 value4, float fvalue5, float fvalue6, float fvalue7, float fvalue8)
{
  if (object->s32_4 != 0)
  {
    FUN_000fd2d4(object->s32_4, object2, object3, value4, fvalue5, fvalue6, fvalue7, fvalue8);
    return;
  }
  if (object->s32_0 == 0)
  {
    return;
  }
  FUN_000ff79c(object->s32_0, object2, object3, value4, fvalue5, fvalue6, fvalue7, fvalue8);
  return;
}
