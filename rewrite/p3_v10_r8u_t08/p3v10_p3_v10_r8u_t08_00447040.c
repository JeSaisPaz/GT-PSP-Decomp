/* GT PSP EBOOT 0x00447040 - leaf helper */
#include "p3_v10_r8u_t08.h"
Arg0Object_80885a *p3v10_p3_v10_r8u_t08_00447040(Arg0Object_80885a *object, u16 *object2, Arg0Object_80885a *object3)
{
  u16 word;
  u16 *aux_ptr;
  if (((void *) object) != object2)
  {
    do
    {
      aux_ptr = ((void *) object) + 4;
      if (object3 != 0)
      {
        word = object->u16_0;
        object3->u16_2 = object->u16_2;
        object3->u16_0 = word;
      }
      object3 = ((void *) object3) + 4;
      object = (void *) aux_ptr;
    }
    while (aux_ptr != object2);
  }
  return object3;
}
