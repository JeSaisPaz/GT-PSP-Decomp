/* GT PSP EBOOT 0x001cb244 - leaf helper */
#include "b07_proj_r2_00.h"
u32 gen_b07_proj_r2_00_001cb244(Arg0Object_5ab6de *value, u32 value2, void *object3)
{
  s32 state;
  fn_str_onfocusleave_0016c2c8(value, value2, object3);
  state = value->s32_1a0;
  if ((-1) < state)
  {
    FUN_001cb190(value, value2);
    FUN_001ca914(value, state);
  }
  FUN_001ca914(value, value->u32_198);
  return 1;
}
