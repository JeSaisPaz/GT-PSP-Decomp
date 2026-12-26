/* GT PSP EBOOT 0x001631fc - leaf helper */
#include "b05_ui_r2_00.h"
float gen_b05_ui_r2_00_001631fc(Arg0Object_e89b7e *value)
{
  s32 state;
  float value_f;
  state = FUN_00162174(value);
  value_f = GenBitsF32((u32) 0x3f000000);
  if (state != 0)
  {
    value_f = GenBitsF32((u32) GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_001631fc_1, value->ptr_80)->u32_20);
  }
  return value_f;
}
