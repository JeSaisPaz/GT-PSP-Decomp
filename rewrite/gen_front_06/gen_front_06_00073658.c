/* GT PSP EBOOT 0x00073658 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00073658(u32 value, u32 value2)
{
  GenFrame_00073658 frame;
  s32 offset;
  s32 result;
  gen_callee_8f6f21_002b45f0(frame.f_3c, value2);
  gen_callee_0827f4_000715e4(value, frame.f_2c, frame.f_3c, 4);
  if (3 < frame.f_34)
  {
    offset = gen_callee_e5526b_000717b0(value, gen_str_0049c074);
    result = offset + 0xc;
    if (offset != 0)
    {
      gen_callee_26a6f8_002f0458(gt_fpu_from_bits(frame.f_2c[0]), result);
      gen_callee_278c41_002f0468(gt_fpu_from_bits(frame.f_24), result);
      gen_callee_62ab3b_002f0470(gt_fpu_from_bits(frame.f_20), result);
    }
  }
  if (((GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc)) != gen_arru8_00571298) && ((offset = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c[0]) + (-4), 0xffffffff), offset < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc), frame.f_40);
  }
  return;
}
