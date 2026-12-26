/* GT PSP EBOOT 0x001b5f80 - leaf helper */
#include "g2x_extra.h"
u32 fn_str_mnodeevent_001b5f80(Arg0Object_572581 *object)
{
  Frame_001b5f80 frame;
  s32 state;
  FnPtr_001b5f80_ptr word;
  s32 status;
  word = (FnPtr_001b5f80_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001b5f80_ptr, GT_LOAD_P(Vtable_001b5f80_object, object->ptr_0)->ptr_108));
  FUN_b23f_00381eb8(frame.slot_2c, gen_str_004a1c04, frame.slot_2f);
  (*word)(object, frame.slot_2c);
  if (((GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc), &frame.slot_30);
  }
  status = FUN_001f9934();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  FUN_7570_0038951c(object, gen_str_004a1c10, gt_u32_from_ptr((const void *) gen_func_001b62f8), 0);
  FUN_7570_0038951c(object, gen_arru8_004a1c18, gt_u32_from_ptr((const void *) gen_func_001b6264), 0);
  return FUN_7570_0038951c(object, gen_str_004a1c20, gt_u32_from_ptr((const void *) gen_func_001b6264), 0);
}
