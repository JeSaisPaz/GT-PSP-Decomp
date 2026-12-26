/* GT PSP EBOOT 0x0029ee28 - leaf helper */
#include "r5_up86.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void *r5_up86_0029ee28(void *value, s32 value2)
{
  GenFrame_0029ee28 frame;
  void *handle;
  s32 offset;
  s32 state;
  gen_callee_58b1fe_002a75dc(frame.f_2c);
  offset = 0;
  if (0 < value2)
  {
    while (1)
    {
      handle = gen_callee_8b64cd_002a7a8c(frame.f_2c, gen_arru8_004aeb5c);
      state = offset + 1;
      gen_callee_0e0f6b_002a78a0(handle, offset);
      if (value2 == state)
        break;
      offset = state;
      if (0 < state)
      {
        gen_callee_8e4181_002a7a8c(frame.f_2c, gen_tbl_004aeb58);
      }
    }

  }
  handle = gen_callee_36b104_002a7540(frame.f_2c);
  gen_callee_5728a8_00384f44(value, handle);
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((offset = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), offset < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
  }
  return value;
}
