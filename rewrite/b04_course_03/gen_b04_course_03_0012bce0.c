/* GT PSP EBOOT 0x0012bce0 - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_0012bce0(Arg0Object_a63ab1 *value, u32 value2, s32 value3, s32 value4)
{
  Frame_0012bce0 frame;
  u32 result;
  s32 state;
  u64 code = ((u64) (u32) value4 << 32) | (u32) value3;
  (void) value2;
  result = FUN_001323fc();
  state = FUN_0013256c(result, code);
  if (state != 0x26)
  {
    if ((value->s32_8 == value3) && (value->s32_c == value4))
    {
      return 1;
    }
    FUN_0012bbe0(value);
    result = FUN_001323fc();
    state = fn_str_partsinfo_tbd_00133918(result, code, &frame.slot_20);
    if (state != 0)
    {
      value->s32_10 = state;
      value->u32_14 = frame.slot_20;
      value->s32_8 = value3;
      value->s32_c = value4;
      return 1;
    }
  }
  return 0;
}
