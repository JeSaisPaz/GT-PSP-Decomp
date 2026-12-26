/* GT PSP EBOOT 0x003dfbd0 - leaf helper */
#include "p2r4_b15_00.h"
LocalView_p2r4_b15_00_003dfbd0_ptr *gen_p2r4_b15_00_003dfbd0(u32 value, Arg1Object_2330da *object2, s32 value3)
{
  LocalView_p2r4_b15_00_003dfbd0_ptr *object_ptr;
  u32 word;
  u32 data_word;
  LocalView_p2r4_b15_00_003dfbd0_ptr2 *item_ptr;
  LocalView_p2r4_b15_00_003dfbd0_tmp3 *node_ptr;
  (void) value;
  object_ptr = FUN_0035e344(0x1c);
  if (object_ptr != 0)
  {
    word = object2->u32_14;
    data_word = object2->u32_c;
    object_ptr->u32_18 = value3;
    object_ptr->u32_14 = word;
    object_ptr->u32_c = data_word;
    node_ptr = (void *) GT_LOAD_P(void, object2->voidptr_c);
    object2->u32_14 = value3 + object2->u32_14;
    object2->u32_18 = object2->u32_18 - value3;
    GT_STORE_P(object_ptr->ptr_10 , object2);
    if (node_ptr != 0)
    {
      GT_STORE_P(node_ptr->ptr_10 , object_ptr);
    }
    item_ptr = GT_LOAD_P(LocalView_p2r4_b15_00_003dfbd0_ptr2, object2->ptr_0);
    GT_STORE_P(object2->ptr_c , (void *) ((void *) object_ptr));
    if (item_ptr == 0)
    {
      object_ptr->u32_0 = 0;
    }
    else
    {
      object_ptr->u32_4 = 0;
      GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) item_ptr));
      GT_STORE_P(object_ptr->ptr_8 , GT_LOAD_P(LocalView_p2r4_b15_00_NestedView_003dfbd0_1, item_ptr->ptr_0));
      if (GT_LOAD_P(LocalView_p2r4_b15_00_NestedView_003dfbd0_1, item_ptr->ptr_0) != 0)
      {
        GT_STORE_P(GT_LOAD_P(LocalView_p2r4_b15_00_NestedView_003dfbd0_1, item_ptr->ptr_0)->ptr_4 , object_ptr);
      }
      GT_STORE_P(item_ptr->ptr_0 , (LocalView_p2r4_b15_00_NestedView_003dfbd0_1 *) object_ptr);
    }
  }
  return object_ptr;
}
