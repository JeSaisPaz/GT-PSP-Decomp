/* GT PSP EBOOT 0x00445e50 - leaf helper */
#include "p3_v10_r8u_t07.h"
u32 *p3v10_p3_v10_r8u_t07_00445e50(u32 *object, u32 *object2, u32 *object3)
{
  u32 word;
  u32 value;
  u32 data_word;
  LocalView_p3_v10_r8u_t07_00445e50_ptr *object_ptr;
  LocalView_p3_v10_r8u_t07_00445e50_ptr *item_ptr;
  u32 *aux_ptr;
  for (; object != object2; object = (u32 *) (((u8 *) object) + 84))
  {
    if (object3 != 0)
    {
      object_ptr = (void *) object;
      item_ptr = (void *) object3;
      do
      {
        word = object_ptr->u32_4;
        value = object_ptr->u32_8;
        data_word = object_ptr->u32_c;
        item_ptr->u32_0 = object_ptr->u32_0;
        object_ptr = ((void *) object_ptr) + 0x10;
        aux_ptr = ((void *) item_ptr) + 0x10;
        item_ptr->u32_4 = word;
        item_ptr->u32_8 = value;
        item_ptr->u32_c = data_word;
        item_ptr = (void *) aux_ptr;
      }
      while (((void *) object_ptr) != ((u32 *) (((u8 *) object) + 80)));
      *aux_ptr = object_ptr->u32_0;
    }
    object3 = (u32 *) (((u8 *) object3) + 84);
  }

  return object3;
}
