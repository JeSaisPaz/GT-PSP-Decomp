/* GT PSP EBOOT 0x001301a0 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_001301a0(Arg0Object_ae7e99 *value, u32 value2)
{
  (void) value2;
  Frame_001301a0 frame;
  u32 result;
  s32 state;
  u8 word;
  s32 status;
  s32 mode;
  word = 1;
  status = value->s32_f0;
  mode = value->s32_f4;
  if ((status != (-1)) || (mode != (-1)))
  {
    result = FUN_001323fc();
    state = FUN_9718_001328dc(result, ((u64) (u32) (mode) << 32) | (u32) (status));
    word = state != 0;
    if (word)
    {
      result = FUN_001323fc();
      FUN_53eb_00132584(result, ((u64) (u32) (mode) << 32) | (u32) (status), frame.slot_20);
      value->u8_15d = frame.slot_1b;
    }
  }
  return (u8) (word);
}
