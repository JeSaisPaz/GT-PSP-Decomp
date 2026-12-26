/* GT PSP EBOOT 0x00128810 - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_00128810(u32 value, u64 code)
{
  Frame_00128810 frame;
  u32 result;
  result = FUN_001323fc();
  FUN_00132584(result, code, &frame);
  return fn_str_copy_disable_00133a60(gt_ptr_from_u32(value), frame.slot_1a);
}
