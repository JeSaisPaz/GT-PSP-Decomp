/* GT PSP EBOOT 0x00130f78 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_00130f78(u64 code)
{
  Frame_00130f78 frame;
  u32 result;
  s32 state;
  result = FUN_001323fc();
  state = FUN_001328dc(result, code);
  result = 0;
  if (state != 0)
  {
    result = FUN_001323fc();
    FUN_00132584(result, code, &frame);
    if ((frame.slot_30 != (-1)) || ((result = 0, frame.slot_2c != (-1))))
    {
      result = FUN_001323fc();
      state = FUN_001328dc(result, ((u64) frame.slot_2c << 32) | frame.slot_30);
      if (state == 0)
      {
        result = 0;
      }
      else
      {
        gen_data_004ee968 = FUN_6e44_0035e344(0xd0);
        result = FUN_001323fc();
        FUN_00132584(result, ((u64) frame.slot_2c << 32) | frame.slot_30, gt_ptr_from_u32(gen_data_004ee968));
        result = 1;
      }
    }
  }
  return result;
}
