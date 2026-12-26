/* GT PSP EBOOT 0x00162434 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_00162434(Arg0Object_02aae4 *value)
{
  s32 state;
  u32 word;
  state = FUN_00162174(value);
  word = 1;
  if ((state == 0) || ((GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162434_1, value->ptr_80)->u32_30 & 0x140) != 0x140))
  {
    word = 0;
  }
  return word;
}
