/* GT PSP EBOOT 0x001287c8 - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_001287c8(u64 code)
{
  Frame_001287c8 frame;
  u32 result;
  result = FUN_001323fc();
  FUN_00132584(result, code, &frame);
  return (u8) (frame.slot_1a);
}
