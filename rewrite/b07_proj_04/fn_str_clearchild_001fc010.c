/* GT PSP EBOOT 0x001fc010 - leaf helper */
#include "b07_proj_04.h"
u32 fn_str_clearchild_001fc010(Arg0Object_be52d1 *object)
{
  Frame_001fc010 frame;
  s32 state;
  FnPtr_001fc010_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001fc010_ptr, GT_LOAD_P(Vtable_001fc010_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_2c, gen_str_004a4a30, frame.slot_2f);
  (*word)(object, &frame.slot_2c);
  if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), &frame.slot_30);
  }
  status = FUN_0020b03c();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  FUN_b23f_0038450c(object, gen_arru8_004f2f14, gen_code_001fbc9c);
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00489b9c));
  frame.slot_1c = gen_data_00489ba0;
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00489b94));
  frame.slot_24 = gen_data_00489b98;
  FUN_0040b43c(object, gen_str_004a49cc, &frame.slot_20, &frame.slot_28);
  FUN_00383108(object, gen_str_004a4a40, gt_u32_from_ptr((const void *)gen_func_001fbb74));
  FUN_00383108(object, gen_str_004a4a4c, gt_u32_from_ptr((const void *)gen_func_001fba1c));
  FUN_00383108(object, gen_str_004a4a58, gt_u32_from_ptr((const void *)gen_func_001fb904));
  FUN_00383108(object, gen_str_004a4a64, gt_u32_from_ptr((const void *)gen_func_001fb7f4));
  FUN_00383108(object, gen_str_004a4a70, gt_u32_from_ptr((const void *)gen_func_001fb69c));
  return FUN_00383108(object, gen_str_004a4a80, gt_u32_from_ptr((const void *)gen_func_001fbcdc));
}
