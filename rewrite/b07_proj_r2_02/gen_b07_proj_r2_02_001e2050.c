/* GT PSP EBOOT 0x001e2050 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e2050(s32 value, u32 value2, s32 value3)
{
  Frame_001e2050 frame;
  if (value3 == 0)
  {
    thunk_FUN_e927_00165188(frame.slot_30, gen_arrs32_004f2ed8, 0, 0);
    FUN_001e1e90(value, value2, frame.slot_30);
    FUN_002579ec(frame.slot_30);
  }
  else
  {
    FUN_001b76c0(frame.slot_28, value3, 0, 0);
    FUN_6c6e_00165244(frame.slot_24, frame.slot_28);
    FUN_002579ec(frame.slot_28);
    FUN_001e1e90(value, value2, frame.slot_24);
    FUN_001e1d98(&frame.slot_2c, value);
    if (frame.slot_2c == 0)
    {
      FUN_00257b7c(gen_str_004a3a08);
    }
    FUN_fcfe_0016635c(frame.slot_2c, 0, 0, value + 0x160, value + 0x164);
    FUN_4202_002579ec(&frame.slot_2c);
    FUN_002579ec(frame.slot_24);
  }
  return;
}
