/* GT PSP EBOOT 0x00446f5c - leaf helper */
#include "p3_v10_r8u_t07.h"
void p3v10_p3_v10_r8u_t07_00446f5c(Arg2Object_600614 *object, u32 *object2, Arg2Object_600614 *object3)
{
  u32 word;
  u32 value;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  if (((void *) object2) != object)
  {
    do
    {
      value = object3->u32_4;
      data_word = object3->u32_8;
      field_value = object3->u32_c;
      raw_word = object3->u32_10;
      word = object3->u32_14;
      object->u32_0 = object3->u32_0;
      object->u32_14 = word;
      object->u32_4 = value;
      object->u32_8 = data_word;
      object->u32_c = field_value;
      object->u32_10 = raw_word;
      object = ((void *) object) + 0x18;
    }
    while (((void *) object2) != object);
  }
  return;
}
