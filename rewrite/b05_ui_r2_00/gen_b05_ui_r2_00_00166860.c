/* GT PSP EBOOT 0x00166860 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00166860(Arg0Object_067c5a *value, u32 *object2, u32 *object3)
{
  s32 state;
  state = FUN_00162174(value);
  if (state == 0)
  {
    FUN_294a_0016635c(value, 0, 0, object2, object3);
    return;
  }
  if (object2 != 0)
  {
    *object2 = GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00166860_1, value->ptr_80)->u32_0;
  }
  if (object3 != 0)
  {
    *object3 = GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00166860_1, value->ptr_80)->u32_4;
  }
  return;
}
