/* GT PSP EBOOT 0x001630dc - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_001630dc(Arg0Object_d079f7 *value)
{
  s32 state;
  u32 word;
  state = FUN_00162174(value);
  word = 1;
  if ((state == 0) || ((GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_001630dc_1, value->ptr_80)->u32_30 & 0x40) == 0))
  {
    word = 0;
  }
  return word;
}
