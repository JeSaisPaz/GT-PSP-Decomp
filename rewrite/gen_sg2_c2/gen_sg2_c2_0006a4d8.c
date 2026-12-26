/* GT PSP EBOOT 0x0006a4d8 - leaf helper */
#include "gen_sg2_c2.h"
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

void gen_sg2_c2_0006a4d8(GenObj_sg2_c2_arg0_61f7fe *value, void *value2)
{
  GenFrame_0006a4d8 frame;
  void *handle;
  void *handle2;
  gen_callee_d2921a_002be6d4(frame.f_30, 0);
  handle = gen_callee_960375_002be690(value2);
  if (handle == ((void *) 0x52455346))
  {
    gen_callee_ec17c4_002be730(frame.f_34, value2, 0);
    handle2 = gen_callee_6f72c5_002be900(frame.f_34);
    gen_callee_a72509_002be6dc(frame.f_34);
    handle = gen_callee_85c97b_003778c4(handle2, gen_arru8_0049b788);
    if (handle == 0)
    {
      gen_callee_ec17c4_002be730(frame.f_38, value2, 2);
      gen_callee_96be46_002bea8c(frame.f_38, &frame.f_2c, 0);
      gen_callee_a72509_002be6dc(frame.f_38);
      if (frame.f_2c != 0)
      {
        gen_callee_70c78b_fixa2b1a1_00068798(frame.f_28, value->f_1c, frame.f_2c);
        handle = GT_LOAD_P(u8, frame.f_28[0]);
        gen_callee_ec17c4_002be730(frame.f_3c, value2, 1);
        handle2 = gen_callee_48f13b_002be8b8(frame.f_3c);
        gen_callee_fbfc56_00069f08(value, handle, handle2);
        gen_callee_a72509_002be6dc(frame.f_3c);
        if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != gen_arru8_00571298) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff) < 1)))
        {
          gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), frame.f_40);
        }
      }
    }
  }
  gen_callee_a72509_002be6dc(frame.f_30);
  return;
}
