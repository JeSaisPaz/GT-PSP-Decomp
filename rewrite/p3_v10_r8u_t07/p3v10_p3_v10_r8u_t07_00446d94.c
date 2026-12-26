/* GT PSP EBOOT 0x00446d94 - leaf helper */
#include "p3_v10_r8u_t07.h"
Arg0Object_600614 *p3v10_p3_v10_r8u_t07_00446d94(Arg0Object_600614 *object, u32 *object2, Arg0Object_600614 *object3)
{
  u32 word;
  u32 value;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  for (; ((void *) object) != object2; object = ((void *) object) + 0x18)
  {
    if (object3 != 0)
    {
      word = object->u32_4;
      value = object->u32_8;
      data_word = object->u32_c;
      field_value = object->u32_10;
      raw_word = object->u32_14;
      object3->u32_0 = object->u32_0;
      object3->u32_4 = word;
      object3->u32_8 = value;
      object3->u32_c = data_word;
      object3->u32_10 = field_value;
      object3->u32_14 = raw_word;
    }
    object3 = ((void *) object3) + 0x18;
  }

  return object3;
}
