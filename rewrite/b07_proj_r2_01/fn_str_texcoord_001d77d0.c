/* GT PSP EBOOT 0x001d77d0 - leaf helper */
#include "b07_proj_r2_01.h"
u32 fn_str_texcoord_001d77d0(Arg0Object_0e23d9 *object)
{
  Frame_001d77d0 frame;
  s32 state;
  FnPtr_001d77d0_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001d77d0_ptr, GT_LOAD_P(Vtable_001d77d0_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_6c, gen_str_004a352c, frame.slot_6f);
  (*word)(object, &frame.slot_6c);
  if (((GT_LOAD_P(u8, frame.slot_6c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_6c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_6c) + (-0xc), &frame.slot_70);
  }
  status = FUN_00161b18();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_fix7dea33_00257930(object->s32_38);
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_001da970));
  GT_STORE_P(frame.slot_18 , (u8 *) GT_LOAD_P(void, gen_ptr_004893f4));
  frame.slot_14 = gen_data_004893f8;
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_004893ec));
  frame.slot_1c = gen_data_004893f0;
  FUN_00402ed8(object, gen_str_004a3440, &frame.slot_18, &frame.slot_20);
  FUN_003838e8(object, gen_str_004a3538, gt_u32_from_ptr((const void *)gen_func_001d810c), gt_u32_from_ptr((const void *)gen_func_001d810c));
  FUN_003838e8(object, gen_str_004a3544, gt_u32_from_ptr((const void *)gen_func_001db050), gt_u32_from_ptr((const void *)gen_func_001db050));
  FUN_003838e8(object, gen_str_004a354c, gt_u32_from_ptr((const void *)gen_func_001da5c0), gt_u32_from_ptr((const void *)gen_func_001da5c0));
  FUN_003838e8(object, gen_str_004a3558, gt_u32_from_ptr((const void *)gen_func_001d9580), gt_u32_from_ptr((const void *)gen_func_001d9580));
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_004893e4));
  frame.slot_24 = gen_data_004893e8;
  GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_004893dc));
  frame.slot_2c = gen_data_004893e0;
  FUN_00402d5c(object, gen_str_004a34b4, &frame.slot_28, &frame.slot_30);
  FUN_003838e8(object, gen_str_004a34bc, gt_u32_from_ptr((const void *)gen_func_001d82c0), gt_u32_from_ptr((const void *)gen_func_001d82c0));
  FUN_003838e8(object, gen_str_004a3474, gt_u32_from_ptr((const void *)gen_func_001d8564), gt_u32_from_ptr((const void *)gen_func_001d8564));
  GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_004893d4));
  frame.slot_34 = gen_data_004893d8;
  GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_004893cc));
  frame.slot_3c = gen_data_004893d0;
  FUN_00402d5c(object, gen_str_004a3490, &frame.slot_38, &frame.slot_40);
  FUN_003838e8(object, gen_str_004a3480, gt_u32_from_ptr((const void *)gen_func_001d8808), gt_u32_from_ptr((const void *)gen_func_001d8808));
  GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_004893c4));
  frame.slot_44 = gen_data_004893c8;
  GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_004893bc));
  frame.slot_4c = gen_data_004893c0;
  FUN_00402be0(object, gen_str_004a349c, &frame.slot_48, &frame.slot_50);
  frame.slot_5c = gen_data_004893b0;
  GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_004893b4));
  frame.slot_54 = gen_data_004893b8;
  GT_STORE_P(frame.slot_60 , (u8 *) GT_LOAD_P(void, gen_ptr_004893ac));
  FUN_00402be0(object, gen_str_004a34a8, &frame.slot_58, &frame.slot_60);
  GT_STORE_P(frame.slot_68 , (u8 *) GT_LOAD_P(void, gen_ptr_004893a4));
  frame.slot_64 = gen_data_004893a8;
  FUN_00402a78(object, gen_str_004a3560, &frame.slot_68);
  FUN_00383108(object, gen_str_004a3568, gt_u32_from_ptr((const void *)gen_func_001dafbc));
  FUN_00383108(object, gen_str_004a3570, gt_u32_from_ptr((const void *)gen_func_001daf28));
  FUN_00383108(object, gen_str_004a3578, gt_u32_from_ptr((const void *)gen_func_001d94ec));
  return FUN_00383108(object, gen_str_004a3580, gt_u32_from_ptr((const void *)gen_func_001dae70));
}
