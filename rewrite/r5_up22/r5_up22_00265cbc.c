/* GT PSP EBOOT 0x00265cbc - leaf helper */
#include "r5_up22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r5_up22_00265cbc(GenObj_up22_arg0_2111a3 *value)
{
  GenFrame_00265cbc frame;
  s32 state;
  u32 *handle;
  gen_callee_1c8986_002a8d84(gen_arru8_004fb060, value);
  if (value != 0)
  {
    handle = ((void *) GT_LOAD_P(void, value->f_4)) + (-0xc);
    if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_311373_0035c804(((void *) GT_LOAD_P(void, value->f_4)) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(handle, frame.f_20);
    }
    gen_callee_585909_00265528(value, 0xc);
  }
  return;
}
