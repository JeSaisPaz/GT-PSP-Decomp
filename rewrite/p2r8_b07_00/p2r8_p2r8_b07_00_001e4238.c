/* GT PSP EBOOT 0x001e4238 - leaf helper */
#include "p2r8_b07_00.h"
void p2r8_p2r8_b07_00_001e4238(float value_float, float value2_float, u32 value3, u32 value4, u32 value5)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  LocalView_p2r8_b07_00_001e4238_tmp *object_ptr;
  LocalView_p2r8_b07_00_001e4238_tmp2 *item_ptr;
  s32 state;
  s32 status;
  /* 0x1e0de0 reads a0..a2: a1, a2 are forwarded untouched from entry */
  state = FUN_001e0de0(value3, value4, value5);
  if (((-1) < state) && ((status = FUN_001e2b00(value3), state < status)))
  {
    item_ptr = FUN_001e1814(value3, state);
    item_ptr->u32_18 = value;
    object_ptr = FUN_001e1814(value3, state);
    object_ptr->u32_1c = value2;
  }
  return;
}
