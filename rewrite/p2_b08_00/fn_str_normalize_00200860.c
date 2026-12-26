/* GT PSP EBOOT 0x00200860 - leaf helper */
#include "p2_b08_00.h"
void fn_str_normalize_00200860(Arg0Object_b0305b *object)
{
  Frame_00200860 frame;
  s32 state;
  FnPtr_00200860_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_00200860_ptr, GT_LOAD_P(Vtable_00200860_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_8c, gen_str_004a4d40, frame.slot_8f);
  (*word)(object, &frame.slot_8c);
  if (((GT_LOAD_P(u8, frame.slot_8c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_8c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_8c) + (-0xc), &frame.slot_90);
  }
  status = FUN_00272a94();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_fix7dea33_00257930(object->s32_38);
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_00200254));
  FUN_c4f7_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_001ffffc));
  FUN_00382fb0(object, gen_str_004a4dc0, gt_u32_from_ptr((const void *)gen_func_00200354));
  GT_STORE_P(frame.slot_18 , (u8 *) GT_LOAD_P(void, gen_ptr_00489d10));
  frame.slot_14 = gen_data_00489d14;
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00489d08));
  frame.slot_1c = gen_data_00489d0c;
  FUN_0040c3c8(object, gen_arru8_004a4dcc, &frame.slot_18, &frame.slot_20);
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00489d00));
  frame.slot_24 = gen_data_00489d04;
  GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00489cf8));
  frame.slot_2c = gen_data_00489cfc;
  FUN_0040c3c8(object, gen_arru8_004a4dd0, &frame.slot_28, &frame.slot_30);
  GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00489cf0));
  frame.slot_34 = gen_data_00489cf4;
  GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_00489ce8));
  frame.slot_3c = gen_data_00489cec;
  FUN_0040c3c8(object, gen_arru8_004a4dd4, &frame.slot_38, &frame.slot_40);
  GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_00489ce0));
  frame.slot_44 = gen_data_00489ce4;
  GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_00489cd8));
  frame.slot_4c = gen_data_00489cdc;
  FUN_0040c3c8(object, gen_arru8_004a4dd8, &frame.slot_48, &frame.slot_50);
  GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_00489cd0));
  frame.slot_54 = gen_data_00489cd4;
  GT_STORE_P(frame.slot_60 , (u8 *) GT_LOAD_P(void, gen_ptr_00489cc8));
  frame.slot_5c = gen_data_00489ccc;
  FUN_0040c3c8(object, gen_arru8_004a4ddc, &frame.slot_58, &frame.slot_60);
  GT_STORE_P(frame.slot_68 , (u8 *) GT_LOAD_P(void, gen_ptr_00489cc0));
  frame.slot_64 = gen_data_00489cc4;
  GT_STORE_P(frame.slot_70 , (u8 *) GT_LOAD_P(void, gen_ptr_00489cb8));
  frame.slot_6c = gen_data_00489cbc;
  FUN_0040c3c8(object, gen_arru8_004a4de0, &frame.slot_68, &frame.slot_70);
  GT_STORE_P(frame.slot_78 , (u8 *) GT_LOAD_P(void, gen_ptr_00489cb0));
  frame.slot_74 = gen_data_00489cb4;
  GT_STORE_P(frame.slot_80 , (u8 *) GT_LOAD_P(void, gen_ptr_00489ca8));
  frame.slot_7c = gen_data_00489cac;
  FUN_0040c3c8(object, gen_arru8_004a4de4, &frame.slot_78, &frame.slot_80);
  FUN_7570_003838e8(object, gen_str_004a4de8, gt_u32_from_ptr((const void *)gen_func_00200704), gt_u32_from_ptr((const void *)gen_func_00200704));
  FUN_7570_003838e8(object, gen_str_004a4df4, gt_u32_from_ptr((const void *)gen_func_00200570), gt_u32_from_ptr((const void *)gen_func_00200570));
  GT_STORE_P(frame.slot_88 , (u8 *) GT_LOAD_P(void, gen_ptr_00489ca0));
  frame.slot_84 = gen_data_00489ca4;
  FUN_0040c8dc(object, gen_str_004a4e00, &frame.slot_88, 0);
  return;
}
