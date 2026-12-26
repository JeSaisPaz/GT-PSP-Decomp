/* GT PSP EBOOT 0x0016316c - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_0016316c(Arg0Object_061848 *value)
{
  s32 state;
  u32 word;
  state = FUN_00162174(value);
  word = 1;
  if ((state == 0) || ((GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_0016316c_1, value->ptr_80)->u32_30 & 0x400) == 0))
  {
    word = 0;
  }
  return word;
}
