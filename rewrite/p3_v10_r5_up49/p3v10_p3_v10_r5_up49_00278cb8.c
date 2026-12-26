/* GT PSP EBOOT 0x00278cb8 - leaf helper */
#include "p3_v10_r5_up49.h"
void p3v10_p3_v10_r5_up49_00278cb8(void *value, s32 *object2)
{
  Frame_00278cb8 frame;
  u32 result;
  s32 state;
  state = *object2;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_004ad368);
  }
  result = FUN_00277cc0(state);
  FUN_0028da38(frame.slot_20, result, object2);
  FUN_002785c8(value, frame.slot_20);
  FUN_002579ec(frame.slot_20);
  return;
}
