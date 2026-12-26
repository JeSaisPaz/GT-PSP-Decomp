/* GT PSP EBOOT 0x001ca694 - leaf helper */
#include "p2r3_b07_00.h"
void gen_p2r3_b07_00_001ca694(u32 value, u32 value2, u32 value3)
{
  LocalView_p2r3_b07_00_001ca694_tmp *aux_ptr;
  LocalView_p2r3_b07_00_001ca694_tmp *state;
  state = (LocalView_p2r3_b07_00_001ca694_tmp *) FUN_35d9_001ca03c(value, value2);
  if (state != 0)
  {
    state = (LocalView_p2r3_b07_00_001ca694_tmp *) FUN_2dd3_001ca1f4(value, value2);
    state->u32_20 = (state->u32_20 & 0xfff7ffff) | ((value3 & 1) << 0x13);
  }
  return;
}
