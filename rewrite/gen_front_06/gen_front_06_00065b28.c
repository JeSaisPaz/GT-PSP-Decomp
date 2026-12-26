/* GT PSP EBOOT 0x00065b28 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00065b28(float value_float, s32 value2, u32 value3, u32 value4)
{
  u32 value = gt_fpu_bits(value_float);
  s32 state;
  void *handle;
  gen_callee_340e1e_003304e0(value2);
  state = gen_callee_bf296a_00066020(value2 + 0x1b0, value3, value4);
  if (state != 0)
  {
    handle = gen_callee_e0eac2_000669a0(state, 4);
    state = gen_callee_86e3f0_0038f734(handle);
    if (state != 0)
    {
      gen_callee_3a7e41_0006c870(gt_fpu_from_bits(value), state);
    }
  }
  gen_callee_811320_0033057c(value2);
  return;
}
