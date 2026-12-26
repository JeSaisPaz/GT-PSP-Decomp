/* GT PSP EBOOT 0x00162b20 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00162b20(Arg0Object_a0a3dd *value, s32 *object2, s32 *object3, s32 *object4, s32 *object5)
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
    if (object4 != 0)
    {
      *object4 = 0;
    }
    if (object5 != 0)
    {
      *object5 = 0;
    }
  }
  else
  {
    if (object2 != 0)
    {
      *object2 = (s32) GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162b20_1, value->ptr_80)->s16_28;
    }
    if (object3 != 0)
    {
      *object3 = (s32) GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162b20_1, value->ptr_80)->s16_2a;
    }
    if (object4 != 0)
    {
      *object4 = (s32) GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162b20_1, value->ptr_80)->s16_2c;
    }
    if (object5 != 0)
    {
      *object5 = (s32) GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162b20_1, value->ptr_80)->s16_2e;
    }
  }
  return;
}
