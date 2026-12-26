/* GT PSP EBOOT 0x0012e854 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012e854(Arg0Object_64956d *value, u32 value2)
{
  (void) value2;
  Frame_0012e854 frame;
  u32 result;
  result = FUN_001323fc();
  FUN_53eb_00132584(result, ((u64) (u32) (value->u32_7c) << 32) | (u32) (value->u32_78), frame.slot_30);
  return (u16) (frame.slot_2a);
}
