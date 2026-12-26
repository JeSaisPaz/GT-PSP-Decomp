/* GT PSP EBOOT 0x0012e988 - leaf helper */
#include "b04_course_04.h"
s32 gen_b04_course_04_0012e988(Arg0Object_98ed76 *value, u32 value2)
{
  (void) value2;
  Frame_0012e988 frame;
  u32 result;
  float value_f;
  result = FUN_001323fc();
  FUN_53eb_00132584(result, ((u64) (u32) (value->u32_34) << 32) | (u32) (value->u32_30), frame.slot_90);
  value_f = (float) FUN_00344f04((float) frame.slot_72, gen_arru8_0056550c);
  return gt_fpu_trunc_w(value_f);
}
