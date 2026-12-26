/* GT PSP EBOOT 0x003a6ca0 - leaf helper */
#include "p2r9g_b14_00.h"
void p2r9g_p2r9g_b14_00_003a6ca0(Arg0Object_ff126e *object, s32 value2, Arg2Object_635591 *object3)
{
  u32 word;
  u32 value;
  u32 data_word;
  u32 field_value;
  u32 *aux_ptr;
  LocalView_p2r9g_b14_00_003a6ca0_ptr3 *object_ptr;
  LocalView_p2r9g_b14_00_003a6ca0_ptr3 *item_ptr;
  s32 offset;
  if (value2 != 0)
  {
    offset = 0;
    do
    {
      if (object != 0)
      {
        object_ptr = (void *) object;
        item_ptr = (void *) object3;
        if (((((u32) ((__UINTPTR_TYPE__) object3)) | ((u32) ((__UINTPTR_TYPE__) object))) & 3) == 0)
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
          while (((void *) item_ptr) != (((void *) object3) + 0xa0));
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
            aux_ptr = ((void *) object_ptr) + 0x10;
            object_ptr->u32_8 = data_word;
            object_ptr->u32_c = field_value;
            object_ptr = (void *) aux_ptr;
          }
          while (((void *) item_ptr) != (((void *) object3) + 0xa0));
          *aux_ptr = item_ptr->u32_0;
        }
        word = object3->u32_a8;
        GT_STORE_P(object->ptr_a4 , (void *) gen_tbl_004bf528);
        object->u32_a8 = word;
      }
      offset = offset + 1;
      object = (Arg0Object_ff126e *) (((u8 *) object) + 172);
    }
    while (value2 != offset);
  }
  return;
}
