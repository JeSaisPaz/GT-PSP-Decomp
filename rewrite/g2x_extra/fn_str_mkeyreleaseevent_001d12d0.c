/* GT PSP EBOOT 0x001d12d0 - leaf helper */
#include "g2x_extra.h"
u32 fn_str_mkeyreleaseevent_001d12d0(Arg0Object_6de486 *object)
{
  Frame_001d12d0 frame;
  s32 state;
  FnPtr_001d12d0_ptr word;
  s32 status;
  word = (FnPtr_001d12d0_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001d12d0_ptr, GT_LOAD_P(Vtable_001d12d0_object, object->ptr_0)->ptr_108));
  FUN_b23f_00381eb8(frame.slot_1c, gen_str_004a2d34, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_001d1b30();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  return FUN_b23f_0038450c(object, gen_arru8_004f2f14, gen_code_001d13bc);
}
