/* GT PSP EBOOT 0x0012e944 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012e944(Arg0Object_80dba3 *value, u32 value2)
{
  (void) value2;
  Frame_0012e944 frame;
  u32 result;
  result = FUN_001323fc();
  FUN_53eb_00132584(result, ((u64) (u32) (value->u32_3c) << 32) | (u32) (value->u32_38), frame.slot_30);
  return (u8) (frame.slot_21 == '\x01');
}
