/* GT PSP EBOOT 0x00202244 - leaf helper */
#include "p2_b08_00.h"
void fn_str_end_value_00202244(Arg0Object_235b1a *object)
{
  Frame_00202244 frame;
  s32 state;
  FnPtr_00202244_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_00202244_ptr, GT_LOAD_P(Vtable_00202244_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_3c, gen_str_004a4eb0, frame.slot_3f);
  (*word)(object, &frame.slot_3c);
  if (((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), state < 1)))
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
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_002026f0));
  FUN_7570_003838e8(object, gen_str_004a4e2c, gt_u32_from_ptr((const void *)gen_func_00201528), gt_u32_from_ptr((const void *)gen_func_00201528));
  FUN_7570_003838e8(object, gen_str_004a4e38, gt_u32_from_ptr((const void *)gen_func_002016d8), gt_u32_from_ptr((const void *)gen_func_002016d8));
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00489d94));
  frame.slot_1c = gen_data_00489d98;
  FUN_0040cd98(object, gen_str_004a4edc, &frame.slot_20);
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00489d8c));
  frame.slot_24 = gen_data_00489d90;
  FUN_0040d138(object, gen_str_004a4eec, &frame.slot_28);
  GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00489d84));
  frame.slot_2c = gen_data_00489d88;
  FUN_0040cd98(object, gen_str_004a4efc, &frame.slot_30);
  GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00489d7c));
  frame.slot_34 = gen_data_00489d80;
  FUN_0040d138(object, gen_str_004a4f08, &frame.slot_38);
  return;
}
