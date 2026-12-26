/* GT PSP EBOOT 0x004240a0 - leaf helper */
#include "p2_b16_01.h"
Arg0Object_876862 *gen_p2_b16_01_004240a0(Arg0Object_876862 *value, Arg1Object_48968c *value2)
{
  LocalView_p2_b16_01_004240a0_tmp *object_ptr;
  if (((void *) value) != value2)
  {
    FUN_003fc860(value, value->u32_8);
    GT_STORE_P(value->ptr_c , ((void *) value) + 4);
    value->u32_8 = 0;
    GT_STORE_P(value->ptr_10 , ((void *) value) + 4);
    object_ptr = GT_LOAD_P(LocalView_p2_b16_01_004240a0_tmp, value2->ptr_8);
    value->u32_14 = 0;
    if (object_ptr != 0)
    {
      object_ptr = FUN_00423f70(value, object_ptr, gt_u32_from_ptr(((void *) value) + 4));
      GT_STORE_P(value->ptr_8 , (void *) object_ptr);
      while (object_ptr->s32_8 != 0)
      {
        object_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
      }

      GT_STORE_P(value->ptr_c , object_ptr);
      object_ptr = GT_LOAD_P(void, value->voidptr_8);
      while (object_ptr->s32_c != 0)
      {
        object_ptr = GT_LOAD_P(void, object_ptr->voidptr_c);
      }

      GT_STORE_P(value->ptr_10 , object_ptr);
      value->u32_14 = value2->u32_14;
    }
  }
  return value;
}
