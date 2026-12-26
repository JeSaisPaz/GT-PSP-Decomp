/* GT PSP EBOOT 0x0012eb74 - leaf helper */
#include "b04_course_04.h"
void gen_b04_course_04_0012eb74(u32 value, u32 *object2, s32 *object3, s32 *object4, u32 *object5)
{
  Frame_0012eb74 frame;
  u32 result;
  (void) value;
  result = FUN_001323fc();
  FUN_00132584(result, ((u64) ((u32 *) gt_ptr_from_u32(value))[17] << 32) | ((u32 *) gt_ptr_from_u32(value))[16], &frame);
  *object2 = (u32) frame.slot_24;
  *object3 = (s32) frame.slot_26;
  *object4 = (s32) frame.slot_25;
  *object5 = (u32) frame.slot_2c;
  return;
}
