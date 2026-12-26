/* GT PSP EBOOT 0x0012ea38 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012ea38(Arg0Object_90e8b7 *value, u32 value2)
{
  (void) value2;
  Frame_0012ea38 frame;
  u32 result;
  result = FUN_001323fc();
  FUN_53eb_00132584(result, ((u64) (u32) (value->u32_2c) << 32) | (u32) (value->u32_28), frame.slot_30);
  return (u16) (frame.slot_28);
}
