/* GT PSP EBOOT 0x001ddc08 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001ddc08(Arg0Object_ec2efc *value, void *value2, u32 value3)
{
  Frame_001ddc08 frame;
  FUN_003304e0(gen_arru8_004f15fc);
  FUN_001c0de0(frame.slot_30, value2, value3);
  if ((((void *) value) + 0x20c) != frame.slot_30)
  {
    FUN_8cdc_00257ad8(((void *) value) + 0x20c, frame.slot_30[0]);
  }
  FUN_002579ec(frame.slot_30);
  value->u32_224 = 1;
  FUN_0033057c(gen_arru8_004f15fc);
  return;
}
