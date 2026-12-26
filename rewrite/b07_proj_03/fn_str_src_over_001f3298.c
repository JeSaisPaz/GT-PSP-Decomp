/* GT PSP EBOOT 0x001f3298 - leaf helper */
#include "b07_proj_03.h"
void fn_str_src_over_001f3298(Arg0Object_7a6453 *object)
{
  Frame_001f3298 frame;
  s32 state;
  FnPtr_001f3298_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001f3298_ptr, GT_LOAD_P(Vtable_001f3298_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_6c, gen_str_004a43ec, frame.slot_6f);
  (*word)(object, &frame.slot_6c);
  if (((GT_LOAD_P(u8, frame.slot_6c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_6c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_6c) + (-0xc), &frame.slot_70);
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
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_001f2ea0));
  FUN_00386004(object, gen_arru8_004f2f24, gen_code_001f2c34);
  GT_STORE_P(frame.slot_18 , (u8 *) GT_LOAD_P(void, gen_ptr_00489a54));
  frame.slot_14 = gen_data_00489a58;
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00489a4c));
  frame.slot_1c = gen_data_00489a50;
  FUN_00407958(object, gen_str_004a4398, &frame.slot_18, &frame.slot_20);
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00489a44));
  frame.slot_24 = gen_data_00489a48;
  GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00489a3c));
  frame.slot_2c = gen_data_00489a40;
  FUN_00407958(object, gen_str_004a4480, &frame.slot_28, &frame.slot_30);
  GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00489a34));
  frame.slot_34 = gen_data_00489a38;
  GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_00489a2c));
  frame.slot_3c = gen_data_00489a30;
  FUN_00407958(object, gen_str_004a448c, &frame.slot_38, &frame.slot_40);
  GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_00489a24));
  frame.slot_44 = gen_data_00489a28;
  GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_00489a1c));
  frame.slot_4c = gen_data_00489a20;
  FUN_004077dc(object, gen_str_004a43b8, &frame.slot_48, &frame.slot_50);
  GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_00489a14));
  frame.slot_54 = gen_data_00489a18;
  FUN_004081ec(object, gen_str_004a438c, 0, &frame.slot_58);
  GT_STORE_P(frame.slot_60 , (u8 *) GT_LOAD_P(void, gen_ptr_00489a0c));
  frame.slot_5c = gen_data_00489a10;
  FUN_004081ec(object, gen_str_004a4498, 0, &frame.slot_60);
  GT_STORE_P(frame.slot_68 , (u8 *) GT_LOAD_P(void, gen_ptr_00489a04));
  frame.slot_64 = gen_data_00489a08;
  FUN_004081ec(object, gen_arru8_004a44a0, 0, &frame.slot_68);
  return;
}
