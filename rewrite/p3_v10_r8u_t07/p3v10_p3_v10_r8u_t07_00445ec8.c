/* GT PSP EBOOT 0x00445ec8 - leaf helper */
#include "p3_v10_r8u_t07.h"
Arg2Object_5a3ef1 *p3v10_p3_v10_r8u_t07_00445ec8(Arg0Object_57365e *object, u16 *object2, Arg2Object_5a3ef1 *object3)
{
  u16 word;
  u16 value;
  u16 data_word;
  for (; ((void *) object) != object2; object = (void *) (&object->u16_8))
  {
    if (object3 != 0)
    {
      word = object->u16_2;
      value = object->u16_4;
      data_word = object->u16_6;
      object3->u16_0 = object->u16_0;
      object3->u16_2 = word;
      object3->u16_4 = value;
      object3->u16_6 = data_word;
    }
    object3 = ((void *) object3) + 8;
  }

  return object3;
}
