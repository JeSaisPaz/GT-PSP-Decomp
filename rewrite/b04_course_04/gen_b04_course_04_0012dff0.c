/* GT PSP EBOOT 0x0012dff0 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012dff0(Arg0Object_6216ce *value, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
  Frame_0012dff0 frame;
  u32 result;
  s32 state;
  FUN_0012db20(value);
  result = FUN_001323fc();
  state = fn_str_raceinfo_tbd_00132748(result, ((u64) (u32) (value4) << 32) | (u32) (value3), frame.slot_20);
  if (state != 0)
  {
    value->s32_18 = state;
  }
  return (u8) (state != 0);
}
