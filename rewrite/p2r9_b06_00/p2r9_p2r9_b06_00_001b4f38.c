/* GT PSP EBOOT 0x001b4f38 - leaf helper */
#include "p2r9_b06_00.h"
void p2r9_p2r9_b06_00_001b4f38(Arg0Object_e4611c *value, Arg1Object_7be634 *object2, Arg2Object_d4d6af *value3)
{
  Frame_001b4f38 frame;
  u32 result;
  LocalView_p2r9_b06_00_001b4f38_tmp2 *object_ptr;
  LocalView_p2r9_b06_00_001b4f38_ptr *item_ptr;
  u32 call_result;
  FnPtr_001b4f38_ptr2 word;
  u32 out_value;
  FUN_1eba_00257a28(object2);
  if (object2->s32_48 == 0)
  {
    item_ptr = GT_LOAD_P(void, value->voidptr_4);
  }
  else
  {
    FUN_001b4bac(object2->s32_48, object2);
    item_ptr = GT_LOAD_P(void, value->voidptr_4);
  }
  GT_LOAD_FN(Vcall_001b4f38_1, GT_LOAD_P(Vtable_001b4f38_ptr, item_ptr->ptr_0)->ptr_18c)(item_ptr, value3);
  FUN_003304ec(gen_arru8_004f0c2c);
  object_ptr = GT_LOAD_P(void, value3->voidptr_54);
  if (GT_LOAD_P(LocalView_p2r9_b06_00_001b4f38_tmp2, value3->ptr_50) == 0)
  {
    GT_STORE_P(value->ptr_c , object2);
  }
  else
  {
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9_b06_00_001b4f38_tmp2, value3->ptr_50)->ptr_54 , object2);
  }
  if (object_ptr == 0)
  {
    GT_STORE_P(value->ptr_10 , object2);
  }
  else
  {
    GT_STORE_P(object_ptr->ptr_50 , object2);
  }
  object_ptr = GT_LOAD_P(LocalView_p2r9_b06_00_001b4f38_tmp2, value3->ptr_50);
  object2->s32_54 = value3->s32_54;
  GT_STORE_P(object2->ptr_50 , object_ptr);
  FUN_001b66cc(object2, value);
  GT_STORE_P(value3->ptr_50 , 0);
  value3->u32_54 = 0;
  FUN_8cdc_001b66cc(value3, 0);
  FUN_00330584(gen_arru8_004f0c2c);
  call_result = value->u32_4;
  result = FUN_00277cc0(value3);
  FUN_00279e18(call_result, result);
  FUN_00257970(value3);
  word = GT_LOAD_FN(FnPtr_001b4f38_ptr2, GT_LOAD_P(Vtable_001b4f38_object2, object2->ptr_0)->ptr_108);
  out_value = FUN_00277db0(object2);
  FUN_d690_00381eb8(frame.slot_2c, out_value, frame.slot_2f);
  (*word)(object2, frame.slot_2c);
  if (((void *) (((LocalView_p2r9_b06_00_001b4f38_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9_b06_00_001b4f38_tmp2, frame.slot_2c[0]) + (-0xc))))) == gen_arru8_00570fd0)
  {
    item_ptr = GT_LOAD_P(void, value->voidptr_4);
  }
  else
  {
    if (gt_gen_xadd_0035c804(((LocalView_p2r9_b06_00_001b4f38_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9_b06_00_001b4f38_tmp2, frame.slot_2c[0]) + (-4))), 0xffffffff) < 1)
    {
      FUN_0038142c(((LocalView_p2r9_b06_00_001b4f38_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9_b06_00_001b4f38_tmp2, frame.slot_2c[0]) + (-0xc))), &frame.slot_30);
      item_ptr = GT_LOAD_P(void, value->voidptr_4);
    }
    else
    {
      item_ptr = GT_LOAD_P(void, value->voidptr_4);
    }
  }
  GT_LOAD_FN(Vcall_001b4f38_1, GT_LOAD_P(Vtable_001b4f38_ptr, item_ptr->ptr_0)->ptr_188)(item_ptr, object2);
  return;
}
