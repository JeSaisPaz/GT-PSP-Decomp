/* GT PSP EBOOT 0x00075d98 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00075d98(u32 *object, s8 *object2)
{
  GenFrame_00075d98 frame;
  s32 state;
  if ((*object2) != '\0')
  {
    gen_callee_b79965_00068798(frame.f_1c, *object, object2);
    gen_callee_1227d7_00072850(object, GT_LOAD_P(u8, frame.f_1c[0]));
    if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
    }
  }
  return;
}
