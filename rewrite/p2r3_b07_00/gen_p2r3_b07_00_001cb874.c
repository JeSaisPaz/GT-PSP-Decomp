/* GT PSP EBOOT 0x001cb874 - leaf helper */
#include "p2r3_b07_00.h"
u32 gen_p2r3_b07_00_001cb874(u32 value, u32 value2)
{
  LocalView_p2r3_b07_00_001cb874_tmp *aux_ptr;
  u32 word;
  LocalView_p2r3_b07_00_001cb874_tmp *state;
  state = (LocalView_p2r3_b07_00_001cb874_tmp *) FUN_35d9_001ca03c(value, value2);
  word = 0;
  if (state != 0)
  {
    state = (LocalView_p2r3_b07_00_001cb874_tmp *) FUN_001cafe8(value, value2);
    word = (state->u32_20 & 0x7ffff) >> 0x12;
  }
  return word;
}
