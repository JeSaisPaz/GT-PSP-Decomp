/* GT PSP EBOOT 0x0012c5cc - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012c5cc(u32 value, u32 value2, Arg2Object_7ccd7f *object3)
{
  Frame_0012c5cc frame;
  u32 result;
  u32 call_result;
  s32 state;
  u32 out_value;
  (void) value;
  (void) value2;
  result = FUN_001323fc();
  out_value = FUN_00132578(result, ((u64) (u32) (value2) << 32) | (u32) (value));
  call_result = FUN_001323fc();
  state = FUN_00132544(call_result, out_value, 0x22, &frame.slot_30);
  if (state != 0)
  {
    object3->u32_18 = frame.slot_18;
    object3->u32_0 = frame.slot_30;
    object3->u32_4 = frame.slot_2c;
    object3->u32_8 = frame.slot_28;
    object3->u32_c = frame.slot_24;
    object3->u32_10 = frame.slot_20;
    object3->u32_14 = frame.slot_1c;
  }
  return (u8) (state != 0);
}
