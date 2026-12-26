/* GT PSP EBOOT 0x00162878 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00162878(Arg0Object_189ee7 *value, u32 value2)
{
  s32 state;
  u32 word;
  state = FUN_00162174(value);
  if (state != 0)
  {
    word = GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162878_1, value->ptr_80)->u32_30;
    if ((value2 & 0xff) != (word & 1))
    {
      GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162878_1, value->ptr_80)->u32_30 = (word & 0xfffffffe) | (value2 & 1);
      value->u32_e4 = value->u32_e4 | 4;
    }
  }
  return;
}
