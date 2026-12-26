/* GT PSP EBOOT 0x001775c0 - leaf helper */
#include "p2r2_b05_00.h"
u32 gen_p2r2_b05_00_001775c0(Arg0Object_6ef347 *value, Arg1Object_f968cb *object2)
{
  u32 word;
  LocalView_p2r2_b05_00_001775c0_tmp2 *object_ptr;
  LocalView_p2r2_b05_00_001775c0_ptr *item_ptr;
  LocalView_p2r2_b05_00_001775c0_ptr2 *node_ptr;
  node_ptr = (void *) (&value->ptr_18);
  word = 0;
  FUN_003304e0(((void *) value) + 0x20);
  if (GT_LOAD_P(LocalView_p2r2_b05_00_001775c0_ptr2, value->ptr_18) != node_ptr)
  {
    object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_001775c0_tmp2, value->ptr_1c);
    if (((void *) object2) != ((void *) (&object_ptr->u32_8)))
    {
      FUN_00257ad8(object2, object_ptr->u32_8);
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_001775c0_tmp2, value->ptr_1c);
    }
    FUN_00358094(object_ptr);
    FUN_002579ec(&object_ptr->u32_8);
    thunk_FUN_2d65_00257c54(object_ptr, 0xc, 4);
    if (node_ptr != GT_LOAD_P(LocalView_p2r2_b05_00_001775c0_ptr2, value->ptr_18))
    {
      item_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_001775c0_ptr, object2->ptr_0);
      while (1)
      {
        if (item_ptr == 0)
        {
          FUN_00257b7c(gen_str_0049ef7c);
        }
        object_ptr = (void *) GT_LOAD_FN(Vcall_001775c0_1, GT_LOAD_P(Vtable_001775c0_ptr, item_ptr->ptr_0)->ptr_110)(item_ptr, GT_LOAD_P(LocalView_p2r2_b05_00_001775c0_tmp2, value->ptr_1c)->u32_8, gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x1c))));
        word = 1;
        if (object_ptr == 0)
          goto label_1;
        object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_001775c0_tmp2, value->ptr_1c);
        FUN_00358094(object_ptr);
        FUN_002579ec(&object_ptr->u32_8);
        thunk_FUN_2d65_00257c54(object_ptr, 0xc, 4);
        if (GT_LOAD_P(void, node_ptr->voidptr_0) == node_ptr)
          break;
        item_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_001775c0_ptr, object2->ptr_0);
      }

    }
    word = 1;
  }
  label_1:
  FUN_73c9_0033057c(((void *) value) + 0x20);

  return word;
}
