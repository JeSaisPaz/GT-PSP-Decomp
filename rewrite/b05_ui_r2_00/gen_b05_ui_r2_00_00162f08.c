/* GT PSP EBOOT 0x00162f08 - leaf helper */
#include "b05_ui_r2_00.h"
s32 gen_b05_ui_r2_00_00162f08(Arg0Object_ff2222 *value)
{
  s32 state;
  s32 word;
  state = FUN_00162174(value);
  word = 0;
  if (state != 0)
  {
    word = (s32) GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162f08_1, value->ptr_80)->s16_2a;
  }
  return word;
}
