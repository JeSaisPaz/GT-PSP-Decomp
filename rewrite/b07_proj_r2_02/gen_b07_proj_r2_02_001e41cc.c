/* GT PSP EBOOT 0x001e41cc - leaf helper */
#include "b07_proj_r2_02.h"
u32 gen_b07_proj_r2_02_001e41cc(Arg0Object_5a1f1b *value, u32 value2, void *object3)
{
  s32 state;
  fn_str_onfocusleave_0016c2c8(value, value2, object3);
  state = value->s32_1a4;
  if ((-1) < state)
  {
    FUN_70d5_001e2eec(value, value2);
    FUN_001e3c4c(value, state);
  }
  FUN_70d5_001e3c4c(value, value->u32_19c);
  return 1;
}
