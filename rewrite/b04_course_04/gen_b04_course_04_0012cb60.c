/* GT PSP EBOOT 0x0012cb60 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012cb60(u32 value1, u32 value2, u32 value3)
{
  Frame_0012ec5c frame;
  u64 code = ((u64) value2 << 32) | value1;
  u32 result;
  s32 state;
  result = FUN_001323fc();
  state = FUN_0013256c(result, code);
  if (state == 0x26)
  {
    result = FUN_001323fc();
    state = FUN_e041_00132584(result, code, &frame);
    if (state == 0)
    {
      return 0;
    }
  }
  result = FUN_001323fc();
  state = FUN_e041_00132584(result, code, gt_ptr_from_u32(value3));
  if (state == 0)
  {
    return 0;
  }
  return 1;
}
