/* GT PSP EBOOT 0x001afbb0 - leaf helper */
#include "p2_b06_00.h"
u32 fn_str_mproject_001afbb0(Arg0Object_d0bd85 *object)
{
  Frame_001afbb0 frame;
  s32 state;
  FnPtr_001afbb0_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001afbb0_ptr, GT_LOAD_P(Vtable_001afbb0_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_004a167c, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_001fc3b4();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_001b0158));
  FUN_00383108(object, gen_str_004a16b4, gt_u32_from_ptr((const void *)gen_func_001afdc0));
  FUN_00383108(object, gen_str_004a16c0, gt_u32_from_ptr((const void *)gen_func_001af880));
  return FUN_00383108(object, gen_str_004a16d4, gt_u32_from_ptr((const void *)gen_func_001afce4));
}
