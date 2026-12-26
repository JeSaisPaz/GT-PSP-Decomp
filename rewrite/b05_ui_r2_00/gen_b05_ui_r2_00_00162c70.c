/* GT PSP EBOOT 0x00162c70 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00162c70(Arg0Object_549881 *value, u32 *object2, u32 *object3)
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
      *object2 = GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162c70_1, value->ptr_80)->u32_10;
    }
    if (object3 != 0)
    {
      *object3 = GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162c70_1, value->ptr_80)->u32_14;
    }
  }
  return;
}
