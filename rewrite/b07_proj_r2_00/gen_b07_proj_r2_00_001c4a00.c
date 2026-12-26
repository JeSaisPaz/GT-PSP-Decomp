/* GT PSP EBOOT 0x001c4a00 - leaf helper */
#include "b07_proj_r2_00.h"
u32 gen_b07_proj_r2_00_001c4a00(u32 value, Arg1Object_8b7d3d *value2, u32 value3)
{
  Frame_001c4a00 frame;
  s32 state;
  s32 status;
  FUN_00381eb8(&frame.slot_2c, gen_str_004a2654, frame.slot_2f);
  FUN_6016_001c3234(frame.slot_28, value2, &frame.slot_2c);
  if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), &frame.slot_30);
  }
  if (GT_LOAD_P(LocalView_b07_proj_r2_00_001c4a00_obj1, frame.slot_28[0]) == 0)
  {
    FUN_00257b7c(gen_str_004a265c);
  }
  GT_LOAD_FN(Vcall_001c4a00_1, GT_LOAD_P(Vtable_001c4a00_obj1, GT_LOAD_P(LocalView_b07_proj_r2_00_001c4a00_obj1, frame.slot_28[0])->ptr_0)->ptr_108)(GT_LOAD_P(LocalView_b07_proj_r2_00_001c4a00_obj1, frame.slot_28[0]), value3);
  status = value2->s32_3c;
  if (status == 0)
  {
    FUN_00257b7c(gen_str_004a2384);
  }
  FUN_00278e50(status, frame.slot_28);
  FUN_650c_001af840(value, frame.slot_28);
  FUN_002579ec(frame.slot_28);
  return value;
}
