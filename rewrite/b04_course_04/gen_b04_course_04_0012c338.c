/* GT PSP EBOOT 0x0012c338 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012c338(u32 value, u32 value2, Arg2Object_0bf040 *object3)
{
  Frame_0012c338 frame;
  u32 result;
  s32 state;
  u32 call_result;
  u32 out_value;
  s32 status;
  (void) value;
  (void) value2;
  result = FUN_001323fc();
  state = FUN_0013256c(result, ((u64) (u32) (value2) << 32) | (u32) (value));
  call_result = FUN_001323fc();
  out_value = FUN_00132578(call_result, ((u64) (u32) (value2) << 32) | (u32) (value));
  if ((state == 0) && ((status = FUN_00134cb4(gen_data_004ee97c, out_value, &frame.slot_70), status != 0)))
  {
    object3->u32_40 = frame.slot_38;
    object3->u32_0 = frame.slot_70;
    object3->u32_4 = frame.slot_6c;
    object3->u32_44 = frame.slot_34;
    object3->u32_8 = frame.slot_68;
    object3->u32_c = frame.slot_64;
    object3->u32_10 = frame.slot_60;
    object3->u32_14 = frame.slot_5c;
    object3->u32_18 = frame.slot_58;
    object3->u32_1c = frame.slot_54;
    object3->u32_20 = frame.slot_50;
    object3->u32_24 = frame.slot_4c;
    object3->u32_28 = frame.slot_48;
    object3->u32_2c = frame.slot_44;
    object3->u8_30 = frame.slot_30;
    object3->u32_38 = frame.slot_40;
    object3->u32_3c = frame.slot_3c;
    return 1;
  }
  return 0;
}
