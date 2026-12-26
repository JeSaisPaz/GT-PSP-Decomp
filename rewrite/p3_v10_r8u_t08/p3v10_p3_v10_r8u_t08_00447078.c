/* GT PSP EBOOT 0x00447078 - leaf helper */
#include "p3_v10_r8u_t08.h"
void p3v10_p3_v10_r8u_t08_00447078(u32 *object, u32 *object2, u32 *object3)
{
  u32 word;
  u32 value;
  u32 data_word;
  LocalView_p3_v10_r8u_t08_00447078_ptr *object_ptr;
  LocalView_p3_v10_r8u_t08_00447078_ptr *item_ptr;
  if (object2 != object)
  {
    do
    {
      object_ptr = (void *) object3;
      item_ptr = (void *) object;
      do
      {
        word = object_ptr->u32_4;
        value = object_ptr->u32_8;
        data_word = object_ptr->u32_c;
        item_ptr->u32_0 = object_ptr->u32_0;
        object_ptr = ((void *) object_ptr) + 0x10;
        item_ptr->u32_4 = word;
        item_ptr->u32_8 = value;
        item_ptr->u32_c = data_word;
        item_ptr = ((void *) item_ptr) + 0x10;
      }
      while (((void *) object_ptr) != ((u32 *) (((u8 *) object3) + 112)));
      object = (u32 *) (((u8 *) object) + 112);
    }
    while (object2 != object);
  }
  return;
}
