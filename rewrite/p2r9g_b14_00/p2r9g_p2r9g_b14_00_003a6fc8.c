/* GT PSP EBOOT 0x003a6fc8 - leaf helper */
#include "p2r9g_b14_00.h"
Arg2Object_ff126e *p2r9g_p2r9g_b14_00_003a6fc8(Arg0Object_635591 *object, u32 *object2, Arg2Object_ff126e *object3)
{
  u32 word;
  u32 value;
  u32 data_word;
  u32 field_value;
  u32 *aux_ptr;
  LocalView_p2r9g_b14_00_003a6fc8_ptr3 *object_ptr;
  LocalView_p2r9g_b14_00_003a6fc8_ptr3 *item_ptr;
  for (; ((void *) object) != object2; object = ((void *) object) + 0xac)
  {
    if (object3 != 0)
    {
      object_ptr = (void *) object3;
      item_ptr = (void *) object;
      if (((((u32) ((__UINTPTR_TYPE__) object)) | ((u32) ((__UINTPTR_TYPE__) object3))) & 3) == 0)
      {
        do
        {
          word = item_ptr->u32_4;
          value = item_ptr->u32_8;
          data_word = item_ptr->u32_c;
          object_ptr->u32_0 = item_ptr->u32_0;
          item_ptr = ((void *) item_ptr) + 0x10;
          aux_ptr = ((void *) object_ptr) + 0x10;
          object_ptr->u32_4 = word;
          object_ptr->u32_8 = value;
          object_ptr->u32_c = data_word;
          object_ptr = (void *) aux_ptr;
        }
        while (((void *) item_ptr) != (((void *) object) + 0xa0));
        *aux_ptr = item_ptr->u32_0;
      }
      else
      {
        do
        {
          word = item_ptr->u32_0;
          value = item_ptr->u32_4;
          data_word = item_ptr->u32_8;
          field_value = item_ptr->u32_c;
          item_ptr = ((void *) item_ptr) + 0x10;
          object_ptr->u32_0 = word;
          object_ptr->u32_4 = value;
          aux_ptr = (void *) (((u8 *) object_ptr) + 16);
          object_ptr->u32_8 = data_word;
          object_ptr->u32_c = field_value;
          object_ptr = (void *) aux_ptr;
        }
        while (((void *) item_ptr) != (((void *) object) + 0xa0));
        *aux_ptr = item_ptr->u32_0;
      }
      word = object->u32_a8;
      GT_STORE_P(object3->ptr_a4 , (void *) gen_tbl_004bf528);
      object3->u32_a8 = word;
    }
    object3 = (Arg2Object_ff126e *) (((u8 *) object3) + 172);
  }

  return object3;
}
