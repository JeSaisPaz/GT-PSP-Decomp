/* GT PSP EBOOT 0x00162da4 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00162da4(Arg0Object_ba35e5 *value, u32 *object2, u32 *object3)
{
  s32 state;
  state = FUN_00162174(value);
  if (state == 0)
  {
    if (object2 != 0)
    {
      *object2 = 0;
    }
    if (object3 != 0)
    {
      *object3 = 0;
    }
  }
  else
  {
    if (object2 != 0)
    {
      *object2 = GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162da4_1, value->ptr_80)->u32_8;
    }
    if (object3 != 0)
    {
      *object3 = GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162da4_1, value->ptr_80)->u32_c;
    }
  }
  return;
}
