/* GT PSP EBOOT 0x0012ec5c - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012ec5c(u32 value)
{
  Frame_0012ec5c frame;
  u32 result;
  s32 state;
  result = FUN_001323fc();
  state = FUN_e041_00132584(result, *(const u64 *) gt_ptr_from_u32(value), &frame);
  if (state != 0)
  {
    if (frame.slot_1b == '\x01')
    {
      return 3;
    }
    if (frame.slot_1b != '\0')
    {
      if (frame.slot_1b == '\x02')
      {
        return 2;
      }
      if (frame.slot_1b != '\x03')
      {
        return 0;
      }
    }
    state = FUN_0012ebfc(value);
    if (0 < state)
    {
      return 1;
    }
  }
  return 0;
}
