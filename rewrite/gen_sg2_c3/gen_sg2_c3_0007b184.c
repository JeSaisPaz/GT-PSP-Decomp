/* GT PSP EBOOT 0x0007b184 - leaf helper */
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

void gen_sg2_c3_0007b184(GenObj_sg2_c3_arg0_4351ce *value, void *value2)
{
  GenFrame_0007b184 frame;
  void *handle;
  void *handle2;
  void *handle3;
  gen_callee_e86059_002be6d4(&frame.f_2c, 0);
  handle = gen_callee_960375_002be690(value2);
  if (handle == ((void *) 0x52455346))
  {
    gen_callee_ec17c4_002be730(frame.f_30, value2, 0);
    handle2 = gen_callee_6f72c5_002be900(frame.f_30);
    gen_callee_a72509_002be6dc(frame.f_30);
    gen_callee_ec17c4_002be730(&frame.f_34, value2, 2);
    frame.f_2c = frame.f_34;
    gen_callee_a72509_002be6dc(&frame.f_34);
    handle = gen_callee_85c97b_003778c4(handle2, gen_arru8_0049c3a8);
    if (handle == 0)
    {
      handle3 = GT_LOAD_P(GenObj_sg2_c3_GenObjNest_0007b184_1, value->f_74);
      gen_callee_eaeaf2_002be730(frame.f_38, value2, 3);
      handle2 = gen_callee_6f72c5_002be900(frame.f_38);
      gen_callee_225b0e_0007ac04(handle3, handle2);
      gen_callee_a72509_002be6dc(frame.f_38);
      handle2 = gen_callee_6f72c5_002be900(&frame.f_2c);
      gen_callee_9268ef_0007ae40(value, handle2, GT_LOAD_P(GenObj_sg2_c3_GenObjNest_0007b184_1, value->f_74)->f_50, GT_LOAD_P(GenObj_sg2_c3_GenObjNest_0007b184_1, value->f_74)->f_51);
    }
    else
    {
      handle = gen_callee_17fae6_003778c4(handle2, gen_arru8_0049c3ac, 3);
      if (handle == 0)
      {
        handle3 = (void *) GT_LOAD_P(void, value->f_1c_ptr);
        handle2 = gen_callee_6f72c5_002be900(&frame.f_2c);
        gen_callee_edf5a4_00068798(frame.f_28, handle3, handle2);
        handle = GT_LOAD_P(u8, frame.f_28[0]);
        gen_callee_ec17c4_002be730(frame.f_3c, value2, 1);
        handle2 = gen_callee_48f13b_002be8b8(frame.f_3c);
        gen_callee_8f2ff7_0007ae68(value, handle, handle2);
        gen_callee_a72509_002be6dc(frame.f_3c);
        if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != gen_arru8_00571298) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff) < 1)))
        {
          gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), frame.f_40);
        }
      }
      else
      {
        gen_callee_02250e_003778c4(handle2, gen_arru8_0049c3b0);
      }
    }
  }
  gen_callee_a72509_002be6dc(&frame.f_2c);
  return;
}
