/* GT PSP EBOOT 0x001ed5e4 - leaf helper */
#include "b07_proj_03.h"
void fn_str_mfunctionevent_001ed5e4(u32 value, u32 value2, s32 value3, void *value4)
{
  Frame_001ed5e4 frame;
  s32 result;
  s32 call_result;
  s32 offset;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_001ecde0(&frame.slot_30, gt_ptr_from_u32(value2));
    thunk_FUN_422e_00272abc(frame.slot_2c, value4);
    offset = frame.slot_30;
    if (frame.slot_30 == 0)
    {
      FUN_00257b7c(gen_str_004a4058);
    }
    FUN_001ed060(offset, frame.slot_2c);
    offset = frame.slot_30;
    if (frame.slot_30 == 0)
    {
      FUN_00257b7c(gen_str_004a4058);
    }
    FUN_001ed550(offset, value3 + (-1));
    if (1 < value3)
    {
      offset = 1;
      do
      {
        result = frame.slot_30;
        value4 = ((u8 *) value4) + 4;
        if (frame.slot_30 == 0)
        {
          FUN_00257b7c(gen_str_004a4058);
        }
        call_result = offset + (-1);
        offset = offset + 1;
        FUN_001ed07c(result, call_result, value4);
      }
      while (value3 != offset);
    }
    FUN_002579ec(frame.slot_2c);
    FUN_4202_002579ec(&frame.slot_30);
  }
  return;
}
