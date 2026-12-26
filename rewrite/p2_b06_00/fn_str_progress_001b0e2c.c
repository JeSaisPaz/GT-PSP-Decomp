/* GT PSP EBOOT 0x001b0e2c - leaf helper */
#include "p2_b06_00.h"
u32 fn_str_progress_001b0e2c(Arg0Object_0984c7 *object)
{
  Frame_001b0e2c frame;
  s32 state;
  FnPtr_001b0e2c_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001b0e2c_ptr, GT_LOAD_P(Vtable_001b0e2c_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_3c, gen_str_004a17cc, frame.slot_3f);
  (*word)(object, &frame.slot_3c);
  if (((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), &frame.slot_40);
  }
  status = FUN_001db9e4();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  FUN_003f9550(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_001b0d10));
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00488968));
  frame.slot_1c = gen_data_0048896c;
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00488960));
  frame.slot_24 = gen_data_00488964;
  FUN_003f9880(object, gen_str_004a17dc, &frame.slot_20, &frame.slot_28);
  GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00488958));
  frame.slot_2c = gen_data_0048895c;
  GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00488950));
  frame.slot_34 = gen_data_00488954;
  FUN_003f9704(object, gen_str_004a17e8, &frame.slot_30, &frame.slot_38);
  return FUN_003838e8(object, gen_str_004a17f4, gen_code_001b0838, gen_code_001b0838);
}
