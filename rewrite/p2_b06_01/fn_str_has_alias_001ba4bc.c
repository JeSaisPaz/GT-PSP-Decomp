/* GT PSP EBOOT 0x001ba4bc - leaf helper */
#include "p2_b06_01.h"
void fn_str_has_alias_001ba4bc(Arg0Object_e6fef5 *object)
{
  Frame_001ba4bc frame;
  s32 state;
  FnPtr_001ba4bc_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001ba4bc_ptr, GT_LOAD_P(Vtable_001ba4bc_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_5c, gen_str_004a1cb0, frame.slot_5f);
  (*word)(object, &frame.slot_5c);
  if (((GT_LOAD_P(u8, frame.slot_5c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_5c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_5c) + (-0xc), &frame.slot_60);
  }
  status = FUN_00277c7c();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_fix7dea33_00257930(object->s32_38);
  }
  object->s32_38 = status;
  FUN_7570_003838e8(object, gen_str_004a1dc0, gt_u32_from_ptr((const void *)gen_func_001b7c34), gt_u32_from_ptr((const void *)gen_func_001b7c34));
  FUN_7570_0038951c(object, gen_arru8_004a1dc8, gt_u32_from_ptr((const void *)gen_func_001b7d28), 0);
  FUN_7570_0038951c(object, gen_arru8_004a1dd0, gt_u32_from_ptr((const void *)gen_func_001b7db0), 0);
  FUN_7570_0038951c(object, gen_str_004a1dd8, gt_u32_from_ptr((const void *)gen_func_001b7d28), 0);
  FUN_7570_0038951c(object, gen_str_004a1de4, gt_u32_from_ptr((const void *)gen_func_001b7db0), 0);
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00488ae0));
  frame.slot_1c = gen_data_00488ae4;
  FUN_003fba28(object, gen_str_004a1df0, &frame.slot_20, 0);
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00488ad8));
  frame.slot_24 = gen_data_00488adc;
  GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00488ad0));
  frame.slot_2c = gen_data_00488ad4;
  FUN_003fb0cc(object, gen_str_004a1c70, &frame.slot_28, &frame.slot_30);
  GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00488ac8));
  frame.slot_34 = gen_data_00488acc;
  GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_00488ac0));
  frame.slot_3c = gen_data_00488ac4;
  FUN_003faf50(object, gen_str_004a1c38, &frame.slot_38, &frame.slot_40);
  GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_00488ab8));
  frame.slot_44 = gen_data_00488abc;
  GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_00488ab0));
  frame.slot_4c = gen_data_00488ab4;
  FUN_003faf50(object, gen_str_004a1c50, &frame.slot_48, &frame.slot_50);
  FUN_7570_0038951c(object, gen_str_004a1e00, gt_u32_from_ptr((const void *)gen_func_001b9f0c), 0);
  FUN_003e2154(object, gen_str_004a1e0c, 0, gt_u32_from_ptr((const void *)gen_func_001b7504));
  FUN_00383108(object, gen_str_004a1e20, gt_u32_from_ptr((const void *)gen_func_001b7440));
  FUN_00383108(object, gen_str_004a1e30, gt_u32_from_ptr((const void *)gen_func_001b7e38));
  FUN_00383108(object, gen_str_004a1e38, gt_u32_from_ptr((const void *)gen_func_001b9080));
  FUN_00383108(object, gen_str_004a1e44, gt_u32_from_ptr((const void *)gen_func_001b9e34));
  FUN_00383108(object, gen_str_004a1e58, gt_u32_from_ptr((const void *)gen_func_001b9844));
  GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_00488aa8));
  frame.slot_54 = gen_data_00488aac;
  FUN_003fba28(object, gen_str_004a1c44, &frame.slot_58, 0);
  return;
}
