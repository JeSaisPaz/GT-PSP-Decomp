/* GT PSP EBOOT 0x003f55b0 - leaf helper */
#include "g2s_split.h"
Arg2Object_cd63f9 *gen_g2s_split_003f55b0(Arg2Object_cd63f9 *object, u32 *object2, Arg2Object_cd63f9 *object3)
{
  u32 word;
  u32 value;
  u32 data_word;
  for (; ((void *) object2) != object; object = ((void *) object) + 8)
  {
    word = object3->u32_0;
    value = object->u32_4;
    data_word = object->u32_0;
    object->u32_4 = object3->u32_4;
    object->u32_0 = word;
    object3->u32_4 = value;
    object3->u32_0 = data_word;
    object3 = ((void *) object3) + 8;
  }

  return object3;
}
