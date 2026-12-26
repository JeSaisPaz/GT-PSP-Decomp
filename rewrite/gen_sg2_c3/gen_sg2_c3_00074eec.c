/* GT PSP EBOOT 0x00074eec - leaf helper */
#include "gen_sg2_c3.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_c3_00074eec(u32 *object, u32 value2)
{
  GenFrame_00074eec frame;
  void *handle;
  void *handle2;
  void *handle3;
  void *handle4;
  u32 result;
  gen_callee_8f6f21_002b45f0(frame.f_3c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_3c);
  handle2 = gen_callee_638d9f_002b456c(frame.f_3c);
  if (0 < frame.f_34)
  {
    handle3 = gen_callee_3e24be_000679a4(*object, gen_tbl_0049c090, 0);
    if (handle3 != 0)
    {
      gen_callee_413974_00066b7c(handle3);
    }
    result = *object;
    handle4 = gen_callee_0c0786_0035e344(0x78);
    gen_callee_711a71_0007ab44(handle4, handle2, result);
    gen_callee_5991d8_0007a8f0(handle4, handle);
    gen_callee_410f69_00066dec(handle4, 1);
    gen_callee_750b75_000672e8(*object, handle4);
  }
  if (((GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc)) != gen_arru8_00571298) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_3c[0]) + (-4), 0xffffffff) < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc), frame.f_40);
  }
  return;
}
