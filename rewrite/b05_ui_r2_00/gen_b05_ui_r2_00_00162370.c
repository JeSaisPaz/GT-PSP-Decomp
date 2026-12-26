/* GT PSP EBOOT 0x00162370 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_00162370(Arg0Object_e52ba1 *value)
{
  s32 state;
  u32 word;
  state = FUN_00162174(value);
  word = 1;
  if ((state == 0) || ((GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162370_1, value->ptr_80)->u32_30 & 0x280) != 0x280))
  {
    word = 0;
  }
  return word;
}
