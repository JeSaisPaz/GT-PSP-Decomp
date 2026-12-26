/* GT PSP EBOOT 0x00213014 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00213014(float value_float, float value2_float, float value3_float, float value4_float, u32 value5, u32 value6)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  u32 value3 = gt_fpu_bits(value3_float);
  u32 value4 = gt_fpu_bits(value4_float);
  Frame_00213014 frame;
  s32 state;
  s32 status;
  s32 mode;
  s32 flag;
  (void) value5;
  state = FUN_00162fb0(value6);
  if (state != 0)
  {
    frame.slot_30[0] = value;
    FUN_c1c1_001669c4(value6, frame.slot_30, 0, 0, 0);
  }
  status = FUN_00162fec(value6);
  if (status != 0)
  {
    frame.slot_30[0] = value2;
    FUN_49e1_001669c4(value6, 0, frame.slot_30, 0, 0);
  }
  mode = FUN_00163028(value6);
  if (mode != 0)
  {
    frame.slot_30[0] = value3;
    FUN_79e4_001669c4(value6, 0, 0, frame.slot_30, 0);
  }
  flag = FUN_00163064(value6);
  if (flag != 0)
  {
    frame.slot_30[0] = value4;
    FUN_53eb_001669c4(value6, 0, 0, 0, frame.slot_30);
  }
  return;
}
