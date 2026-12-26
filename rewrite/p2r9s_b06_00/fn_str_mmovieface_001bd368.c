/* GT PSP EBOOT 0x001bd368 - leaf helper */
#include "p2r9s_b06_00.h"
u32 fn_str_mmovieface_001bd368(u32 value, u32 value2, u32 value3, Arg3Object_a4f4d0 *object4)
{
  Frame_001bd368 frame;
  s32 state;
  LocalView_p2r9s_b06_00_001bd368_ptr *object_ptr;
  (void) value;
  (void) value2;
  (void) value3;
  FUN_001bae4c(frame.slot_28, gt_ptr_from_u32(value2));
  if (frame.slot_28[0] == 0)
  {
    FUN_00257b7c(gen_str_004a1eb4);
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b06_00_001bd368_ptr, object4->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a1e6c);
  }
  GT_LOAD_FN(Vcall_001bd368_1, GT_LOAD_P(Vtable_001bd368_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_2c, object_ptr);
  FUN_001bd2f4(frame.slot_28[0], &frame.slot_2c);
  if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_30);
  }
  return FUN_002579ec(frame.slot_28);
}
