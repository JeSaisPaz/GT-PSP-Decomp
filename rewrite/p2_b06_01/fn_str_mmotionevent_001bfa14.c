/* GT PSP EBOOT 0x001bfa14 - leaf helper */
#include "p2_b06_01.h"
u32 fn_str_mmotionevent_001bfa14(u8 *object, void *object2)
{
  Frame_001bfa14 frame;
  FUN_001bf9d4(frame.slot_1c, object2);
  if (GT_LOAD_P(LocalView_p2_b06_01_NestedView_001bfa14_1, frame.slot_1c[0]) == 0)
  {
    FUN_00257b7c(gen_str_004a22a0);
  }
  FUN_00283eec(&frame.slot_20, GenBitsF32(GT_LOAD_P(LocalView_p2_b06_01_NestedView_001bfa14_1, frame.slot_1c[0])->u32_28));
  if (((void *) object) != (&frame.slot_20))
  {
    FUN_00257ad8(object, frame.slot_20);
  }
  FUN_002579ec(&frame.slot_20);
  return FUN_002579ec(frame.slot_1c);
}
