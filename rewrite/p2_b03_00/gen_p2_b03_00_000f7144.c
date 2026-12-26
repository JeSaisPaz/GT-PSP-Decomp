/* GT PSP EBOOT 0x000f7144 - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f7144(Arg0Object_31e67e *object, float fvalue2, float fvalue3, float fvalue4)
{
  u32 result;
  if (object->s32_4 != 0)
  {
    result = FUN_000fd1e4(object->s32_4, fvalue2, fvalue3, fvalue4);
    return result;
  }
  if (object->s32_0 == 0)
  {
    return 0;
  }
  result = FUN_000ff6ac(object->s32_0, fvalue2, fvalue3, fvalue4);
  return result;
}
