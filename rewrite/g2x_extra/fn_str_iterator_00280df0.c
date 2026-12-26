/* GT PSP EBOOT 0x00280df0 - leaf helper */
#include "g2x_extra.h"
u32 fn_str_iterator_00280df0(Arg0Object_80ec18 *object)
{
  Frame_00280df0 frame;
  s32 state;
  FnPtr_00280df0_ptr word;
  s32 status;
  word = (FnPtr_00280df0_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00280df0_ptr, GT_LOAD_P(Vtable_00280df0_object, object->ptr_0)->ptr_108));
  FUN_b23f_00381eb8(frame.slot_1c, gen_str_004ad7f0, frame.slot_1f);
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
  return FUN_7570_0038951c(object, gen_str_004ad7fc, gt_u32_from_ptr((const void *) gen_func_00281320), 0);
}
