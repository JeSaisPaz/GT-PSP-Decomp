/* GT PSP EBOOT 0x0044735c - leaf helper */
#include "p3_v10_r8u_t08.h"
void p3v10_p3_v10_r8u_t08_0044735c(u32 *object, s32 value2, u32 *object3)
{
  u32 word;
  u32 value;
  u32 data_word;
  LocalView_p3_v10_r8u_t08_0044735c_ptr *object_ptr;
  LocalView_p3_v10_r8u_t08_0044735c_ptr *item_ptr;
  s32 offset;
  if (value2 != 0)
  {
    offset = 0;
    do
    {
      if (object != 0)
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
      }
      offset = offset + 1;
      object = (u32 *) (((u8 *) object) + 112);
    }
    while (value2 != offset);
  }
  return;
}
