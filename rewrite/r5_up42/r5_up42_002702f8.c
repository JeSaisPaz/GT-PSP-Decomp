/* GT PSP EBOOT 0x002702f8 - leaf helper */
#include "r5_up42.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *r5_up42_002702f8(void *value, GenObj_up42_arg1_20cc72 *value2)
{
  GenFrame_002702f8 frame;
  void *handle;
  s32 state;
  gen_callee_58b1fe_002a75dc(frame.f_1c);
  gen_callee_bf6227_002a7800(frame.f_1c, (s32) value2->f_14);
  handle = gen_callee_36b104_002a7540(frame.f_1c);
  gen_callee_5728a8_00384f44(value, handle);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
  }
  return value;
}
