/* GT PSP EBOOT 0x0022ebf4 - leaf helper */
#include "g2x_extra.h"
u32 gen_g2x_extra_0022ebf4(Arg0Object_412f6a *object)
{
  Frame_0022ebf4 frame;
  s32 state;
  FnPtr_0022ebf4_ptr word;
  s32 status;
  word = (FnPtr_0022ebf4_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_0022ebf4_ptr, GT_LOAD_P(Vtable_0022ebf4_object, object->ptr_0)->ptr_108));
  FUN_b23f_00381eb8(frame.slot_1c, gen_arru8_004a8ba8, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_00272a94();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *) gen_func_0022eae4));
  FUN_00383108(object, gen_str_004a8c0c, gt_u32_from_ptr((const void *) gen_func_0022e678));
  return FUN_7570_0038951c(object, gen_str_004a8c14, gt_u32_from_ptr((const void *) gen_func_0022e7a4), 0);
}
