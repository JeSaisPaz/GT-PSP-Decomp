/* GT PSP EBOOT 0x000731cc - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000731cc(u32 value, u32 value2)
{
  GenFrame_000731cc frame;
  void *handle;
  s32 offset;
  u64 result;
  u32 result2;
  gen_callee_8f6f21_002b45f0(frame.f_3c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_3c);
  result = gen_callee_58fe79_00373bf4(handle);
  result2 = gt_fpu_bits(gen_callee_0d9def_0036dec8((s32) result, (s32) (((u64) result) >> 0x20)));
  if (0 < frame.f_34)
  {
    offset = gen_callee_e5526b_000717b0(value, gen_str_0049c074);
    if (offset != 0)
    {
      gen_callee_62ab3b_002f0470(gt_fpu_from_bits(result2), offset + 0xc);
    }
  }
  if (((GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc)) != gen_arru8_00571298) && ((offset = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c[0]) + (-4), 0xffffffff), offset < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc), frame.f_40);
  }
  return;
}
