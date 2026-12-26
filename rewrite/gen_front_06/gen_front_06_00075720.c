/* GT PSP EBOOT 0x00075720 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00075720(void *value, u32 value2)
{
  GenFrame_00075720 frame;
  void *handle;
  s32 state;
  gen_callee_8f6f21_002b45f0(frame.f_20, value2);
  gen_callee_717f63_000715e4(value, &frame.f_2c, frame.f_20, 3);
  handle = gen_callee_638d9f_002b456c(frame.f_20);
  if ((2 < frame.f_18) && ((state = gen_callee_8495db_000716f0(value, 0, handle), state != 0)))
  {
    handle = gen_callee_e0eac2_000669a0(state, 4);
    state = gen_callee_86e3f0_0038f734(handle);
    if (state != 0)
    {
      gen_callee_3b5a4e_0006c51c(gt_fpu_from_bits(frame.f_2c), gt_fpu_from_bits(frame.f_28), gt_fpu_from_bits(frame.f_24), state);
    }
  }
  if (((GT_LOAD_P(u8, frame.f_20[0]) + (-0xc)) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_20[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_20[0]) + (-0xc), frame.f_30);
  }
  return;
}
