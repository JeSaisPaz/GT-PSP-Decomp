/* GT PSP EBOOT 0x00445f24 - leaf helper */
#include "p3_v10_r8u_t07.h"
Arg2Object_2981da *p3v10_p3_v10_r8u_t07_00445f24(Arg0Object_656008 *object, u16 *object2, Arg2Object_2981da *object3)
{
  u16 word;
  u16 value;
  for (; ((void *) object) != object2; object = (void *) (&object->u16_6))
  {
    if (object3 != 0)
    {
      word = object->u16_2;
      value = object->u16_4;
      object3->u16_0 = object->u16_0;
      object3->u16_2 = word;
      object3->u16_4 = value;
    }
    object3 = ((void *) object3) + 6;
  }

  return object3;
}
