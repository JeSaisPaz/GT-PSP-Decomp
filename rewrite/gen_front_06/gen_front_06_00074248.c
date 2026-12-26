/* GT PSP EBOOT 0x00074248 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00074248(u32 *object, u32 value2)
{
  GenFrame_00074248 frame;
  s32 offset;
  gen_callee_8f6f21_002b45f0(frame.f_20, value2);
  gen_callee_16cd10_000715e4(object, frame.f_2c, frame.f_20, 3);
  if (2 < frame.f_18)
  {
    offset = gen_callee_b93134_00066fa8(*object);
    gen_callee_6748ca_00078b18(offset + 4, frame.f_2c);
  }
  if (((GT_LOAD_P(u8, frame.f_20[0]) + (-0xc)) != gen_arru8_00571298) && ((offset = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_20[0]) + (-4), 0xffffffff), offset < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_20[0]) + (-0xc), frame.f_30);
  }
  return;
}
