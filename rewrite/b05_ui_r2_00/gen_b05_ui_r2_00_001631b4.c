/* GT PSP EBOOT 0x001631b4 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_001631b4(Arg0Object_6f9a22 *value)
{
  s32 state;
  u32 word;
  state = FUN_00162174(value);
  word = 1;
  if ((state == 0) || ((GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_001631b4_1, value->ptr_80)->u32_30 & 0x800) == 0))
  {
    word = 0;
  }
  return word;
}
