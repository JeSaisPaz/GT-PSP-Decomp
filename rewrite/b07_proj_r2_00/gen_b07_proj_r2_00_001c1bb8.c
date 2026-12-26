/* GT PSP EBOOT 0x001c1bb8 - leaf helper */
#include "b07_proj_r2_00.h"
u32 gen_b07_proj_r2_00_001c1bb8(u32 value, u32 value2)
{
  Frame_001c1bb8 frame;
  frame.slot_2c = FUN_00277dbc(value2);
  thunk_FUN_00257ab8(frame.slot_28, &frame.slot_2c);
  FUN_00299d14(&frame.slot_30);
  if (frame.slot_30 == 0)
  {
    FUN_00257b7c(gen_str_004a2398);
  }
  FUN_00299890(frame.slot_30, value, frame.slot_28);
  FUN_4202_002579ec(&frame.slot_30);
  FUN_001c0efc(value2);
  return FUN_002579ec(frame.slot_28);
}
