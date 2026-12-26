/* GT PSP EBOOT 0x00075cb8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00075cb8(u32 *object, u32 value2)
{
  GenFrame_00075cb8 frame;
  void *handle;
  GenObj_front_06_00075cb8_ptr *entry;
  s32 state;
  gen_callee_8f6f21_002b45f0(frame.f_2c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_2c);
  handle = gen_callee_354ee7_00373bfc(handle);
  if (frame.f_24 < 1)
  {
    handle = gen_callee_278f26_000674e8(*object, 2);
  }
  entry = gen_callee_e3bb4c_00067080(*object);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00075cb8_1, GT_LOAD_P(GenVt_00075cb8_ptr, entry->f_0)->f_8)(entry, handle, 0, 0);
  }
  handle = gen_callee_2e964b_00071524(object);
  gen_callee_4feded_00077ef4(handle, 0);
  gen_callee_423bf5_00067fc0(*object);
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
  }
  return;
}
