/* GT PSP EBOOT 0x0012e598 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012e598(Arg0Object_115078 *value, u32 value2)
{
  (void) value2;
  Frame_0012e598 frame;
  u32 result;
  result = FUN_001323fc();
  FUN_53eb_00132584(result, ((u64) (u32) (value->u32_44) << 32) | (u32) (value->u32_40), frame.slot_40);
  return (u8) (((u8) (frame.slot_1d - 1U)) < 2);
}
