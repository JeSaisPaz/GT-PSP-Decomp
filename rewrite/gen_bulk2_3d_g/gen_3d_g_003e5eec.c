/* GT PSP EBOOT 0x003e5eec - leaf helper */
#include "gen_bulk2_3d_g.h"

u32 gen_3d_g_003e5eec(u32 value, void *object2)
{
  GenFrame_003e5eec frame;
  s32 state;
  gen_callee3_00384f44(frame.f_1c, object2);
  gen_callee_0029ed50(value, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee2_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
  }
  return value;
}
