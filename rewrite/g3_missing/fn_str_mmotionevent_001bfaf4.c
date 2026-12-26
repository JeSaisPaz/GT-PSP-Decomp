/* GT PSP EBOOT 0x001bfaf4 - leaf helper */
#include "g3_missing.h"
u32 fn_str_mmotionevent_001bfaf4(u8 *object, void *object2)
{
  Frame_001bfaf4 frame;
  FUN_001bf9d4(frame.slot_1c, object2);
  if (GT_LOAD_P(LocalView_g3_missing_NestedView_001bfaf4_1, frame.slot_1c[0]) == 0)
  {
    FUN_00257b7c(gen_str_004a22a0);
  }
  FUN_00283eec(gt_fpu_from_bits(GT_LOAD_P(LocalView_g3_missing_NestedView_001bfaf4_1, frame.slot_1c[0])->u32_24), &frame.slot_20);
  if (((void *) object) != (&frame.slot_20))
  {
    FUN_00257ad8(object, frame.slot_20);
  }
  FUN_002579ec(&frame.slot_20);
  return FUN_002579ec(frame.slot_1c);
}
