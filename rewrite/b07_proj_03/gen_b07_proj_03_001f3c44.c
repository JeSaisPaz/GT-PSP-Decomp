/* GT PSP EBOOT 0x001f3c44 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f3c44(Arg0Object_8f3744 *object, u32 value2)
{
  u8 word;
  s32 offset;
  s32 delta;
  delta = 0;
  while (1)
  {
    offset = GT_LOAD_FN(Vcall_001f3c44_1, GT_LOAD_P(Vtable_001f3c44_object, object->ptr_0)->ptr_1c8)(object);
    word = offset <= delta;
    offset = delta * 0x40;
    delta = delta + 1;
    if (word)
      break;
    FUN_001f7570((offset + object->s32_a8) + 0x30, value2);
  }

  return;
}
