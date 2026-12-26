/* GT PSP EBOOT 0x001f4f9c - leaf helper */
#include "b07_proj_03.h"
void fn_str_end_value_001f4f9c(Arg0Object_1f85ee *object)
{
  Frame_001f4f9c frame;
  s32 state;
  FnPtr_001f4f9c_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001f4f9c_ptr, GT_LOAD_P(Vtable_001f4f9c_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_3c, gen_str_004a4554, frame.slot_3f);
  (*word)(object, &frame.slot_3c);
  if (((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), &frame.slot_40);
  }
  status = FUN_001d4374();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_001f57d0));
  FUN_003838e8(object, gen_str_004a44cc, gt_u32_from_ptr((const void *)gen_func_001f43a8), gt_u32_from_ptr((const void *)gen_func_001f43a8));
  FUN_003838e8(object, gen_str_004a44d8, gt_u32_from_ptr((const void *)gen_func_001f44c4), gt_u32_from_ptr((const void *)gen_func_001f44c4));
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00489ad8));
  frame.slot_1c = gen_data_00489adc;
  FUN_00408758(object, gen_str_004a4584, &frame.slot_20);
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00489ad0));
  frame.slot_24 = gen_data_00489ad4;
  FUN_004089fc(object, gen_str_004a4594, &frame.slot_28);
  GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00489ac8));
  frame.slot_2c = gen_data_00489acc;
  FUN_00408758(object, gen_str_004a45a4, &frame.slot_30);
  GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00489ac0));
  frame.slot_34 = gen_data_00489ac4;
  FUN_004089fc(object, gen_str_004a45b0, &frame.slot_38);
  return;
}
