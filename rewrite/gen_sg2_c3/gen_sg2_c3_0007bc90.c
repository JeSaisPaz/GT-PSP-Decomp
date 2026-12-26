/* GT PSP EBOOT 0x0007bc90 - leaf helper */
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

void gen_sg2_c3_0007bc90(GenObj_sg2_c3_arg0_e50c66 *value, void *value2)
{
  GenFrame_0007bc90 frame;
  void *handle;
  void *handle2;
  void *handle3;
  s32 result;
  u32 result2;
  s32 *handle4;
  gen_callee_e86059_002be6d4(&frame.f_28, 0);
  handle = gen_callee_960375_002be690(value2);
  if (handle == ((void *) 0x49544d46))
  {
    gen_callee_ec17c4_002be730(frame.f_38, value2, 0);
    handle = gen_callee_6f72c5_002be900(frame.f_38);
    gen_callee_a72509_002be6dc(frame.f_38);
    gen_callee_ec17c4_002be730(frame.f_3c, value2, 1);
    handle2 = gen_callee_6f72c5_002be900(frame.f_3c);
    gen_callee_a72509_002be6dc(frame.f_3c);
    if (((handle != 0) && (handle2 != 0)) && ((handle4 = (void *) GT_LOAD_P(GenObj_sg2_c3_GenObjNest_0007bc90_1, value->f_74), (*handle4) == 0)))
    {
      handle3 = (void *) GT_LOAD_P(void, value->f_1c_ptr);
      result = gen_callee_be4eff_0035e344(0x78);
      gen_callee_f1b3d0_0007a880(result, 0, handle3);
      *handle4 = result;
      if (GT_LOAD_P(GenObj_sg2_c3_GenObjNest_0007bc90_1, value->f_74)->f_0 != 0)
      {
        gen_callee_b79965_00068798(&frame.f_24, value->f_1c, handle2);
        gen_callee_e0d210_0007a270(GT_LOAD_P(GenObj_sg2_c3_GenObjNest_0007bc90_1, value->f_74)->f_0, GT_LOAD_P(u8, frame.f_24));
        gen_callee_87299e_0007a260(GT_LOAD_P(GenObj_sg2_c3_GenObjNest_0007bc90_1, value->f_74)->f_0, handle);
        if (((GT_LOAD_P(u8, frame.f_24) + (-0xc)) != gen_arru8_00571298) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_24) + (-4), 0xffffffff) < 1)))
        {
          gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_24) + (-0xc), &frame.f_40);
        }
      }
    }
  }
  else
    if (handle == ((void *) 0x52455346))
  {
    gen_callee_ec17c4_002be730(frame.f_2c, value2, 0);
    handle = gen_callee_6f72c5_002be900(frame.f_2c);
    gen_callee_a72509_002be6dc(frame.f_2c);
    gen_callee_ec17c4_002be730(&frame.f_30, value2, 2);
    frame.f_28 = frame.f_30;
    gen_callee_a72509_002be6dc(&frame.f_30);
    if (handle != 0)
    {
      handle2 = gen_callee_85c97b_003778c4(handle, gen_arru8_0049c3b8);
      if (handle2 == 0)
      {
        gen_callee_9f98f4_00080720((GenObj_sg2_c3_GenObjNest_0007bc90_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_c3_GenObjNest_0007bc90_1, value->f_74)) + 40));
        result2 = value->f_1c;
        handle3 = gen_callee_6f72c5_002be900(&frame.f_28);
        gen_callee_b79965_00068798(&frame.f_24, result2, handle3);
        gen_callee_2150c8_0007b7c8(value, GT_LOAD_P(u8, frame.f_24));
        if (((GT_LOAD_P(u8, frame.f_24) + (-0xc)) != gen_arru8_00571298) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_24) + (-4), 0xffffffff) < 1)))
        {
          gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_24) + (-0xc), frame.f_3e);
        }
      }
      else
      {
        handle2 = gen_callee_85c97b_003778c4(handle, gen_arru8_0049c3bc);
        if (handle2 == 0)
        {
          result2 = value->f_1c;
          handle3 = gen_callee_6f72c5_002be900(&frame.f_28);
          gen_callee_b79965_00068798(&frame.f_24, result2, handle3);
          handle = GT_LOAD_P(u8, frame.f_24);
          gen_callee_ec17c4_002be730(frame.f_34, value2, 1);
          handle3 = gen_callee_48f13b_002be8b8(frame.f_34);
          gen_callee_3d063d_0007b7e8(value, handle, handle3);
          gen_callee_a72509_002be6dc(frame.f_34);
          if (((GT_LOAD_P(u8, frame.f_24) + (-0xc)) != gen_arru8_00571298) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_24) + (-4), 0xffffffff) < 1)))
          {
            gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_24) + (-0xc), &frame.f_3f);
          }
        }
        else
        {
          handle2 = gen_callee_85c97b_003778c4(handle, gen_arru8_0049c3c0);
          if (handle2 != 0)
          {
            gen_callee_02250e_003778c4(handle, gen_arru8_0049c3c4);
          }
        }
      }
    }
  }
  gen_callee_a72509_002be6dc(&frame.f_28);
  return;
}
