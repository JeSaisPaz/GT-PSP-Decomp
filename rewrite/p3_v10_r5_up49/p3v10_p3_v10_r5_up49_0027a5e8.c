/* GT PSP EBOOT 0x0027a5e8 - leaf helper */
#include "p3_v10_r5_up49.h"
void p3v10_p3_v10_r5_up49_0027a5e8(Arg0Object_771779 *object, Arg1Object_09a788 *value2)
{
  LocalView_p3_v10_r5_up49_0027a5e8_tmp *object_ptr;
  FUN_002742d8(object, value2);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004b2da8);
  object_ptr = GT_LOAD_P(void, gen_ptr_004fb05c) + 1;
  GT_STORE_P(object->voidptr_14 , GT_LOAD_P(void, gen_ptr_004fb05c));
  GT_STORE_P(gen_ptr_004fb05c , object_ptr);
  FUN_6c6e_0026572c(((void *) object) + 0x18, ((void *) value2) + 0x18);
  object_ptr = GT_LOAD_P(LocalView_p3_v10_r5_up49_0027a5e8_tmp, value2->ptr_1c);
  GT_STORE_P(object->ptr_1c , object_ptr);
  if (object_ptr != 0)
  {
    FUN_fix706bc5_00257a08(GT_LOAD_P(LocalView_p3_v10_r5_up49_0027a5e8_tmp, value2->ptr_1c));
  }
  object->u32_28 = 0;
  object_ptr = GT_LOAD_P(LocalView_p3_v10_r5_up49_0027a5e8_tmp, value2->ptr_28);
  object->u32_34 = 0;
  object->u32_24 = 0;
  GT_STORE_P(object->ptr_2c , (void *) (&object->u32_24));
  GT_STORE_P(object->ptr_30 , (void *) (&object->u32_24));
  if (object_ptr != 0)
  {
    object_ptr = FUN_00423f70(((void *) object) + 0x20, object_ptr, gt_u32_from_ptr(&object->u32_24));
    GT_STORE_P(object->ptr_28 , (void *) ((void *) object_ptr));
    while (object_ptr->s32_8 != 0)
    {
      object_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
    }

    GT_STORE_P(object->ptr_2c , object_ptr);
    object_ptr = GT_LOAD_P(void, object->voidptr_28);
    while (object_ptr->s32_c != 0)
    {
      object_ptr = GT_LOAD_P(void, object_ptr->voidptr_c);
    }

    GT_STORE_P(object->ptr_30 , object_ptr);
    object->u32_34 = value2->u32_34;
  }
  return;
}
