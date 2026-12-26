/* GT PSP EBOOT 0x0017b474 - leaf helper */
#include "p2r9s_b05_00.h"
u32 fn_str_mtooltipface_0017b474(u32 value, u32 value2, u32 value3, Arg3Object_292ae9 *object4)
{
  Frame_0017b474 frame;
  s32 state;
  LocalView_p2r9s_b05_00_0017b474_ptr *object_ptr;
  (void) value;
  (void) value2;
  (void) value3;
  FUN_0017a844(frame.slot_28, gt_ptr_from_u32(value2));
  if (frame.slot_28[0] == 0)
  {
    FUN_00257b7c(gen_str_0049f400);
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b05_00_0017b474_ptr, object4->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_0049f390);
  }
  GT_LOAD_FN(Vcall_0017b474_1, GT_LOAD_P(Vtable_0017b474_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_2c, object_ptr);
  fn_str_tooltip_0017b34c(frame.slot_28[0], &frame.slot_2c);
  if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_30);
  }
  return FUN_4202_002579ec(frame.slot_28);
}
