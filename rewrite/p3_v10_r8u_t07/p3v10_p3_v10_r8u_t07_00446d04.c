/* GT PSP EBOOT 0x00446d04 - leaf helper */
#include "p3_v10_r8u_t07.h"
u32 *p3v10_p3_v10_r8u_t07_00446d04(Arg0Object_b293d0 *object, u32 *object2, u32 *object3)
{
  u32 word;
  u32 value;
  u32 data_word;
  Arg0Object_b293d0 *object_ptr;
  u32 *aux_ptr;
  while (((void *) object) != object2)
  {
    aux_ptr = ((void *) object) + 0x70;
    if (object3 != 0)
    {
      object_ptr = (void *) object3;
      do
      {
        word = object->u32_4;
        value = object->u32_8;
        data_word = object->u32_c;
        object_ptr->u32_0 = object->u32_0;
        object = ((void *) object) + 0x10;
        object_ptr->u32_4 = word;
        object_ptr->u32_8 = value;
        object_ptr->u32_c = data_word;
        object_ptr = ((void *) object_ptr) + 0x10;
      }
      while (((void *) object) != aux_ptr);
    }
    object3 = (u32 *) (((u8 *) object3) + 112);
    object = (void *) aux_ptr;
  }

  return object3;
}
