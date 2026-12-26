/* GT PSP EBOOT 0x00173108 - leaf helper */
#include "b05_ui_01.h"
u32 gen_b05_ui_01_00173108(Arg0Object_0eb6f1 *object)
{
  Frame_00173108 frame;
  s32 state;
  FnPtr_00173108_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_00173108_ptr, GT_LOAD_P(Vtable_00173108_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_0049ef28, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_001fa414();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  return FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_00173048));
}
