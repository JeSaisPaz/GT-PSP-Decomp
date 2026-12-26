/* GT PSP EBOOT 0x001601c4 - leaf helper */
#include "b05_ui_r2_00.h"
Arg1Object_b293d0 *gen_b05_ui_r2_00_001601c4(Arg1Object_b293d0 *object, Arg1Object_b293d0 *object2)
{
  u32 word;
  u32 value;
  u32 data_word;
  if (object != object2)
  {
    word = object2->u32_4;
    value = object2->u32_8;
    data_word = object2->u32_c;
    object->u32_0 = object2->u32_0;
    object->u32_4 = word;
    object->u32_8 = value;
    object->u32_c = data_word;
  }
  return object;
}
