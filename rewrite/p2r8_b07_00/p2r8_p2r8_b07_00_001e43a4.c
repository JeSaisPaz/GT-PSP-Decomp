/* GT PSP EBOOT 0x001e43a4 - leaf helper */
#include "p2r8_b07_00.h"
float p2r8_p2r8_b07_00_001e43a4(Arg0Object_fca3b0 *value, u32 value2, u32 value3)
{
  LocalView_p2r8_b07_00_001e43a4_tmp *object_ptr;
  s32 state;
  float value_f;
  s32 status;
  status = FUN_1ad3_001e0de0(value, value2, value3);
  if ((status < 0) || ((state = FUN_192f_001e2b00(value), state <= status)))
  {
    value_f = value->f32_160;
  }
  else
  {
    object_ptr = FUN_f2d4_001e1a1c(value, status);
    value_f = GenBitsF32((u32) object_ptr->u32_18);
  }
  return value_f;
}
