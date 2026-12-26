/* GT PSP EBOOT 0x001cb924 - leaf helper */
#include "p2r3_b07_00.h"
u32 gen_p2r3_b07_00_001cb924(u32 value, u32 value2)
{
  LocalView_p2r3_b07_00_001cb924_tmp *aux_ptr;
  u32 word;
  LocalView_p2r3_b07_00_001cb924_tmp *state;
  state = (LocalView_p2r3_b07_00_001cb924_tmp *) FUN_35d9_001ca03c(value, value2);
  word = 0;
  if (state != 0)
  {
    state = (LocalView_p2r3_b07_00_001cb924_tmp *) FUN_001cafe8(value, value2);
    word = (state->u32_20 & 0x3ffff) >> 0x11;
  }
  return word;
}
