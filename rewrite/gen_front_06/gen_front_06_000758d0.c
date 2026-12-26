/* GT PSP EBOOT 0x000758d0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000758d0(void *value, u32 value2)
{
  GenFrame_000758d0 frame;
  void *handle;
  GenObj_front_06_000758d0_ptr *entry;
  s32 state;
  u32 *handle2;
  gen_callee_8f6f21_002b45f0(frame.f_2c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_2c);
  entry = gen_callee_960850_000716f0(value, 0, handle);
  if (entry == 0)
  {
    handle2 = (void *) (GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc));
    if (handle2 == gen_arru32_00571298)
    {
      return;
    }
  }
  else
  {
    GT_LOAD_FN(GenVfn_000758d0_1, GT_LOAD_P(GenVt_000758d0_ptr, entry->f_0)->f_1c)(entry);
    handle2 = (void *) (GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc));
    if (handle2 == gen_arru32_00571298)
    {
      return;
    }
  }
  state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff);
  if (state < 1)
  {
    gen_callee_42d816_0038f554(handle2, frame.f_30);
  }
  return;
}
