/* GT PSP EBOOT 0x00131c2c - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_00131c2c(Arg0Object_98ed76 *value, u32 value2)
{
  (void) value2;
  Frame_00131c2c frame;
  u32 result;
  result = FUN_001323fc();
  FUN_53eb_00132584(result, ((u64) (u32) (value->u32_34) << 32) | (u32) (value->u32_30), frame.slot_90);
  return frame.slot_90[0];
}
