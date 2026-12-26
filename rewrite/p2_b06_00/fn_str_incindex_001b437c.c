/* GT PSP EBOOT 0x001b437c - leaf helper */
#include "p2_b06_00.h"
u32 fn_str_incindex_001b437c(Arg0Object_d70a30 *object)
{
  Frame_001b437c frame;
  s32 state;
  FnPtr_001b437c_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001b437c_ptr, GT_LOAD_P(Vtable_001b437c_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_2c, gen_str_004a1920, frame.slot_2f);
  (*word)(object, &frame.slot_2c);
  if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), &frame.slot_30);
  }
  status = FUN_0019e4e4();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_fix7dea33_00257930(object->s32_38);
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_001b2b2c));
  FUN_7570_0038951c(object, gen_str_004a19f4, gt_u32_from_ptr((const void *)gen_func_001b2b6c), 0);
  FUN_7570_003838e8(object, gen_str_004a18d0, gt_u32_from_ptr((const void *)gen_func_001b2bec), gt_u32_from_ptr((const void *)gen_func_001b2bec));
  frame.slot_1c = gen_data_004889cc;
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_004889c8));
  FUN_003fa438(object, gen_str_004a19fc, &frame.slot_20, 0);
  FUN_00383108(object, gen_str_004a1a08, gt_u32_from_ptr((const void *)gen_func_001b3fd8));
  FUN_00383108(object, gen_str_004a1a14, gt_u32_from_ptr((const void *)gen_func_001b2ce8));
  FUN_00383108(object, gen_str_004a1a1c, gt_u32_from_ptr((const void *)gen_func_001b2e00));
  FUN_00383108(object, gen_str_004a1a24, gt_u32_from_ptr((const void *)gen_func_001b22bc));
  FUN_00383108(object, gen_str_004a1a30, gt_u32_from_ptr((const void *)gen_func_001b3e40));
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_004889c0));
  frame.slot_24 = gen_data_004889c4;
  FUN_003fa2e8(object, gen_str_004a1a40, &frame.slot_28);
  return FUN_00383108(object, gen_str_004a1a4c, gt_u32_from_ptr((const void *)gen_func_001b3988));
}
