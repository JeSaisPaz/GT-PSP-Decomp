/* GT PSP EBOOT 0x001f0360 - leaf helper */
#include "b07_proj_03.h"
u32 fn_str_getbimagepath_001f0360(Arg0Object_a44ba9 *object)
{
  Frame_001f0360 frame;
  s32 state;
  FnPtr_001f0360_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001f0360_ptr, GT_LOAD_P(Vtable_001f0360_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_004a4158, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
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
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_001efc90));
  FUN_00383108(object, gen_str_004a41d8, gt_u32_from_ptr((const void *)gen_func_001eea10));
  FUN_00383108(object, gen_str_004a41e8, gt_u32_from_ptr((const void *)gen_func_001eea98));
  FUN_00383108(object, gen_str_004a41f8, gt_u32_from_ptr((const void *)gen_func_001eeb20));
  FUN_00383108(object, gen_str_004a4208, gt_u32_from_ptr((const void *)gen_func_001eeba8));
  FUN_00383108(object, gen_str_004a4218, gt_u32_from_ptr((const void *)gen_func_001eec30));
  FUN_00383108(object, gen_str_004a4228, gt_u32_from_ptr((const void *)gen_func_001eecb8));
  FUN_00383108(object, gen_str_004a4238, gt_u32_from_ptr((const void *)gen_func_001eed40));
  return FUN_00383108(object, gen_str_004a4248, gt_u32_from_ptr((const void *)gen_func_001ee558));
}
