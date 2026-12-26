/* GT PSP EBOOT 0x0012ad70 - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_0012ad70(Arg0Object_544516 *value)
{
  /* 0x1454d4 writes gear values 0..count only; the 12 copied to the car's +0x108 include the unwritten
     rest of this frame, which lands in GAME.DAT. 0 makes equal games give equal saves. */
  Frame_0012ad70 frame GT_FRAME_INIT;
  u16 word;
  u32 result;
  s32 state;
  u16 *aux_ptr;
  aux_ptr = frame.slot_700;
  result = FUN_001323fc();
  state = FUN_001328dc(result, ((u64) value->u32_44 << 32) | value->u32_40);
  result = 0;
  if (state != 0)
  {
    result = FUN_001323fc();
    FUN_00132584(result, ((u64) value->u32_44 << 32) | value->u32_40, ((u8 *) &frame) + 24);
    result = 1;
    if (frame.slot_6c3 != '\0')
    {
      FUN_0012a51c(value, frame.slot_6b8);
      FUN_001454d4(frame.slot_6b8, ((u32) value->u8_122) * 10, frame.slot_700, 1);
      do
      {
        word = *aux_ptr;
        aux_ptr = (u16 *) (((u8 *) aux_ptr) + 2);
        value->u16_108 = word;
        value = ((void *) value) + 2;
      }
      while (aux_ptr != frame.slot_6e8);
      result = 1;
    }
  }
  return result;
}
