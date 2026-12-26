/* GT PSP EBOOT 0x001bed2c - leaf helper */
#include "p2_b06_01.h"
u32 fn_str_mmoveactor_001bed2c(Arg0Object_f0471a *object)
{
  Frame_001bed2c frame;
  s32 state;
  FnPtr_001bed2c_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001bed2c_ptr, GT_LOAD_P(Vtable_001bed2c_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_5c, gen_str_004a2164, frame.slot_5f);
  (*word)(object, &frame.slot_5c);
  if (((GT_LOAD_P(u8, frame.slot_5c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_5c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_5c) + (-0xc), &frame.slot_60);
  }
  status = FUN_0020b03c();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_fix7dea33_00257930(object->s32_38);
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_001bea88));
  FUN_00386004(object, gen_arru8_004f2f24, gen_code_001be370);
  FUN_00383108(object, gen_str_004a21bc, gt_u32_from_ptr((const void *)gen_func_001be2c4));
  FUN_00383108(object, gen_str_004a21c4, gt_u32_from_ptr((const void *)gen_func_001be278));
  FUN_7570_003838e8(object, gen_str_004a21d4, gt_u32_from_ptr((const void *)gen_func_001beac8), gt_u32_from_ptr((const void *)gen_func_001beac8));
  FUN_7570_003838e8(object, gen_str_004a21e4, gt_u32_from_ptr((const void *)gen_func_001bebb0), gt_u32_from_ptr((const void *)gen_func_001bebb0));
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00488bc4));
  frame.slot_1c = gen_data_00488bc8;
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00488bbc));
  frame.slot_24 = gen_data_00488bc0;
  FUN_003fc1a4(object, gen_str_004a2114, &frame.slot_20, &frame.slot_28);
  GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00488bb4));
  frame.slot_2c = gen_data_00488bb8;
  GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00488bac));
  frame.slot_34 = gen_data_00488bb0;
  FUN_003fc028(object, gen_str_004a2120, &frame.slot_30, &frame.slot_38);
  GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_00488ba4));
  frame.slot_3c = gen_data_00488ba8;
  GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_00488b9c));
  frame.slot_44 = gen_data_00488ba0;
  FUN_003fc028(object, gen_str_004a2128, &frame.slot_40, &frame.slot_48);
  GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_00488b94));
  frame.slot_4c = gen_data_00488b98;
  GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_00488b8c));
  frame.slot_54 = gen_data_00488b90;
  return FUN_003fc028(object, gen_arru8_004a2130, &frame.slot_50, &frame.slot_58);
}
