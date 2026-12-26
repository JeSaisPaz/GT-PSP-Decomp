/* GT PSP EBOOT 0x000f7100 - leaf helper */
#include "p2_b03_00.h"
float gen_p2_b03_00_000f7100(Arg0Object_31e67e *object, u32 value2_word, float fvalue3, float fvalue4)
{
  u8 value2 = (u8) value2_word;
  float value_f;
  if (object->s32_4 != 0)
  {
    value_f = FUN_000fd0a0(object->s32_4, value2, fvalue3, fvalue4);
    return value_f;
  }
  if (object->s32_0 == 0)
  {
    return 0;
  }
  value_f = FUN_000ff568(object->s32_0, value2, fvalue3, fvalue4);
  return value_f;
}
