/* GT PSP EBOOT 0x00285f5c - leaf helper */
#include "g2m_b10.h"
u32 fn_str_hexception_00285f5c(u32 value, u32 value2, u32 value3, Arg3Object_9a6797 *object4)
{
  Frame_00285f5c frame;
  s32 state;
  LocalView_g2m_b10_00285f5c_ptr *object_ptr;
  (void) value;
  (void) value2;
  (void) value3;
  FUN_00285aa0(frame.slot_28, gt_ptr_from_u32(value2));
  if (frame.slot_28[0] == 0)
  {
    FUN_00257b7c(gen_str_004adb60);
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b10_00285f5c_ptr, object4->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004adad4);
  }
  GT_LOAD_FN(Vcall_00285f5c_1, GT_LOAD_P(Vtable_00285f5c_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_2c, object_ptr);
  FUN_00285f54(frame.slot_28[0], &frame.slot_2c);
  if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_30);
  }
  return FUN_4202_002579ec(frame.slot_28);
}
