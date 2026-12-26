/* GT PSP EBOOT 0x001b4c6c - leaf helper */
#include "p2r9_b06_00.h"
void p2r9_p2r9_b06_00_001b4c6c(Arg0Object_ec8948 *value, Arg1Object_5d8022 *object2, Arg2Object_356609 *value3)
{
  Frame_001b4c6c frame;
  LocalView_p2r9_b06_00_001b4c6c_tmp *object_ptr;
  u32 result;
  LocalView_p2r9_b06_00_001b4c6c_ptr *item_ptr;
  FnPtr_001b4c6c_ptr2 word;
  if (object2 != 0)
  {
    FUN_1eba_00257a28(object2);
    if (object2->s32_48 != 0)
    {
      FUN_001b4bac(object2->s32_48, object2);
    }
    FUN_003304ec(gen_arru8_004f0c2c);
    if (value3 == 0)
    {
      object_ptr = (void *) GT_LOAD_P(Arg1Object_5d8022, value->ptr_10);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(Arg1Object_5d8022, value3->ptr_50);
    }
    if (object_ptr == 0)
    {
      GT_STORE_P(value->ptr_c , object2);
    }
    else
    {
      GT_STORE_P(object_ptr->ptr_54 , object2);
    }
    if (value3 == 0)
    {
      GT_STORE_P(value->ptr_10 , object2);
    }
    else
    {
      GT_STORE_P(value3->ptr_50 , object2);
    }
    GT_STORE_P(object2->ptr_50 , object_ptr);
    GT_STORE_P(object2->ptr_54 , value3);
    FUN_001b66cc(object2, value);
    value->s32_8 = value->s32_8 + 1;
    FUN_00330584(gen_arru8_004f0c2c);
    word = GT_LOAD_FN(FnPtr_001b4c6c_ptr2, GT_LOAD_P(Vtable_001b4c6c_object2, object2->ptr_0)->ptr_108);
    result = FUN_00277db0(object2);
    FUN_d690_00381eb8(frame.slot_2c, result, frame.slot_2f);
    (*word)(object2, frame.slot_2c);
    if (((void *) (((LocalView_p2r9_b06_00_001b4c6c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9_b06_00_001b4c6c_tmp, frame.slot_2c[0]) + (-0xc))))) == gen_arru8_00570fd0)
    {
      item_ptr = GT_LOAD_P(LocalView_p2r9_b06_00_001b4c6c_ptr, value->ptr_4);
    }
    else
    {
      if (gt_gen_xadd_0035c804(((LocalView_p2r9_b06_00_001b4c6c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9_b06_00_001b4c6c_tmp, frame.slot_2c[0]) + (-4))), 0xffffffff) < 1)
      {
        FUN_0038142c(((LocalView_p2r9_b06_00_001b4c6c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9_b06_00_001b4c6c_tmp, frame.slot_2c[0]) + (-0xc))), &frame.slot_30);
        item_ptr = GT_LOAD_P(LocalView_p2r9_b06_00_001b4c6c_ptr, value->ptr_4);
      }
      else
      {
        item_ptr = GT_LOAD_P(LocalView_p2r9_b06_00_001b4c6c_ptr, value->ptr_4);
      }
    }
    GT_LOAD_FN(Vcall_001b4c6c_1, GT_LOAD_P(Vtable_001b4c6c_ptr, item_ptr->ptr_0)->ptr_188)(item_ptr, object2);
  }
  return;
}
