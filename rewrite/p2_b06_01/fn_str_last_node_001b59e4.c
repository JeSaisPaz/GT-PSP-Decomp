/* GT PSP EBOOT 0x001b59e4 - leaf helper */
#include "p2_b06_01.h"
u32 fn_str_last_node_001b59e4(Arg0Object_f27ba3 *object)
{
  Frame_001b59e4 frame;
  s32 state;
  FnPtr_001b59e4_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001b59e4_ptr, GT_LOAD_P(Vtable_001b59e4_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_2c, gen_str_004a1b6c, frame.slot_2f);
  (*word)(object, frame.slot_2c);
  if (((GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc), &frame.slot_30);
  }
  status = FUN_001b63dc();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_001b58c8));
  FUN_7570_0038951c(object, gen_str_004a1b78, gt_u32_from_ptr((const void *)gen_func_001b5794), 0);
  FUN_0038951c(object, gen_arru8_004a1b80, gen_code_001b5700, 0);
  FUN_7570_0038951c(object, gen_str_004a1b88, gt_u32_from_ptr((const void *)gen_func_001b5794), 0);
  return FUN_0038951c(object, gen_str_004a1b94, gen_code_001b5700, 0);
}
