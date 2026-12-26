/* GT PSP EBOOT 0x001ca03c - leaf helper */
#include "b07_proj_r2_00.h"
u32 gen_b07_proj_r2_00_001ca03c(Arg0Object_30b5b8 *value, s32 value2)
{
  s32 state;
  u32 word;
  state = FUN_192f_001c9fc4(value);
  if ((state < 1) || ((word = 1, ((value->u32_14c & 4) == 0) && ((value2 < 0) || (state <= value2)))))
  {
    word = 0;
  }
  return word;
}
