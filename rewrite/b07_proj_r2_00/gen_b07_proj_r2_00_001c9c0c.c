/* GT PSP EBOOT 0x001c9c0c - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c9c0c(s32 value, u32 value2, s32 value3)
{
  Frame_001c9c0c frame;
  if (value3 == 0)
  {
    thunk_FUN_e927_00165188(frame.slot_30, gen_arrs32_004f2ed8, 0, 0);
    FUN_001c9a4c(value, value2, frame.slot_30);
    FUN_002579ec(frame.slot_30);
  }
  else
  {
    FUN_001b76c0(frame.slot_28, value3, 0, 0);
    FUN_6c6e_00165244(&frame.slot_24, frame.slot_28);
    FUN_002579ec(frame.slot_28);
    if (frame.slot_24 == 0)
    {
      FUN_00257b7c(gen_str_004a2984);
    }
    FUN_0670_001667b0(frame.slot_24, 1);
    FUN_2462_001c9a4c(value, value2, &frame.slot_24);
    FUN_001c949c(&frame.slot_2c, value);
    if (frame.slot_2c == 0)
    {
      FUN_00257b7c(gen_str_004a2984);
    }
    FUN_fcfe_0016635c(frame.slot_2c, 0, 0, value + 0x158, value + 0x15c);
    FUN_4202_002579ec(&frame.slot_2c);
    FUN_4202_002579ec(&frame.slot_24);
  }
  return;
}
