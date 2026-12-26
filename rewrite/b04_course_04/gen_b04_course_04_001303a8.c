/* GT PSP EBOOT 0x001303a8 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_001303a8(u32 value, s32 value2)
{
  Frame_001303a8 frame;
  u32 result;
  s32 state;
  result = FUN_001323fc();
  FUN_00132584(result, ((u64) ((u32 *) gt_ptr_from_u32(value))[1] << 32) | ((u32 *) gt_ptr_from_u32(value))[0], &frame);
  if ((frame.slot_100 != (-1)) || ((result = 0, frame.slot_fc != (-1))))
  {
    result = FUN_001323fc();
    state = FUN_001328dc(result, ((u64) frame.slot_fc << 32) | frame.slot_100);
    result = 0;
    if (state != 0)
    {
      result = FUN_001323fc();
      FUN_00132584(result, ((u64) frame.slot_fc << 32) | frame.slot_100, ((u8 *) &frame) + 32);
      result = 0;
      if (((value2 == 0x14) && ((result = 0, frame.slot_48 == (-1)))) && (frame.slot_44 == (-1)))
      {
        result = 1;
      }
    }
  }
  return result;
}
