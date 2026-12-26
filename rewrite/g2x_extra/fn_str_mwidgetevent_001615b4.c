/* GT PSP EBOOT 0x001615b4 - leaf helper */
#include "g2x_extra.h"
u32 fn_str_mwidgetevent_001615b4(Arg0Object_608c66 *object)
{
  Frame_001615b4 frame;
  s32 state;
  FnPtr_001615b4_ptr word;
  s32 status;
  word = (FnPtr_001615b4_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001615b4_ptr, GT_LOAD_P(Vtable_001615b4_object, object->ptr_0)->ptr_108));
  FUN_b23f_00381eb8(frame.slot_1c, gen_str_0049e498, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_001b5e60();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  return FUN_0038951c(object, gen_str_0049e4a8, gen_code_0016185c, 0);
}
