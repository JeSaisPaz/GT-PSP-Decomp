/* GT PSP EBOOT 0x001717a4 - leaf helper */
#include "b05_ui_01.h"
void fn_str_end_value_001717a4(VtableObject_b05_ui_01_00487d7c *object)
{
  Frame_001717a4 frame;
  s32 state;
  FnPtr_001717a4_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001717a4_ptr, GT_LOAD_P(Vtable_001717a4_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_3c, gen_str_0049ed44, frame.slot_3f);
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
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_00171b80));
  FUN_003838e8(object, gen_str_0049ecc0, gt_u32_from_ptr((const void *)gen_func_00170c20), gt_u32_from_ptr((const void *)gen_func_00170c20));
  FUN_003838e8(object, gen_str_0049eccc, gt_u32_from_ptr((const void *)gen_func_00170d24), gt_u32_from_ptr((const void *)gen_func_00170d24));
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00487d84));
  frame.slot_1c = gen_data_00487d88;
  FUN_003e8d5c(object, gen_str_0049ed70, &frame.slot_20);
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00487d7c));
  frame.slot_24 = gen_data_00487d80;
  FUN_003e92fc(object, gen_str_0049ed80, &frame.slot_28);
  GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00487d74));
  frame.slot_2c = gen_data_00487d78;
  FUN_003e8d5c(object, gen_str_0049ed90, &frame.slot_30);
  GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00487d6c));
  frame.slot_34 = gen_data_00487d70;
  FUN_003e92fc(object, gen_str_0049ed9c, &frame.slot_38);
  return;
}
