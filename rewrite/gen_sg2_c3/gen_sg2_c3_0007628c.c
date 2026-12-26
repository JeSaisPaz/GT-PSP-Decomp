/* GT PSP EBOOT 0x0007628c - leaf helper */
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

void gen_sg2_c3_0007628c(u32 *object, u32 value2)
{
  GenFrame_0007628c frame;
  void *handle;
  void *handle2;
  void *handle3;
  GenObj_sg2_c3_0007628c_tmp4 *entry;
  u32 result;
  u32 *handle4;
  gen_callee_8f6f21_002b45f0(frame.f_38, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_38);
  handle2 = gen_callee_638d9f_002b456c(frame.f_38);
  if (frame.f_30 < 1)
  {
    handle4 = (void *) (((GenObj_sg2_c3_0007628c_tmp4 *) ((void *) GT_LOAD_P(GenObj_sg2_c3_0007628c_tmp4, frame.f_38[0]) + (-0xc))));
    if (handle4 == gen_arru32_00571298)
    {
      return;
    }
  }
  else
  {
    result = *object;
    handle3 = gen_callee_0c0786_0035e344(0x7c);
    gen_callee_f2694d_0007bfbc(handle3, handle2, result);
    entry = gen_callee_c35605_000669a0(handle3, 3);
    if (entry != 0)
    {
      entry->f_c = 0x24;
      entry->f_10 = (entry->f_10 & 0xfffffffb) | 3;
    }
    gen_callee_b79965_00068798(&frame.f_3c, *object, handle);
    gen_callee_2150c8_0007b7c8(handle3, GT_LOAD_P(GenObj_sg2_c3_0007628c_tmp4, frame.f_3c));
    gen_callee_410f69_00066dec(handle3, 1);
    gen_callee_750b75_000672e8(*object, handle3);
    if ((((void *) (((GenObj_sg2_c3_0007628c_tmp4 *) ((void *) GT_LOAD_P(GenObj_sg2_c3_0007628c_tmp4, frame.f_3c) + (-0xc))))) != gen_arru8_00571298) && ((gt_xadd_0035c804(((GenObj_sg2_c3_0007628c_tmp4 *) ((void *) GT_LOAD_P(GenObj_sg2_c3_0007628c_tmp4, frame.f_3c) + (-4))), 0xffffffff) < 1)))
    {
      gen_callee_42d816_0038f554(((GenObj_sg2_c3_0007628c_tmp4 *) ((void *) GT_LOAD_P(GenObj_sg2_c3_0007628c_tmp4, frame.f_3c) + (-0xc))), frame.f_3f);
    }
    handle4 = (void *) (((GenObj_sg2_c3_0007628c_tmp4 *) ((void *) GT_LOAD_P(GenObj_sg2_c3_0007628c_tmp4, frame.f_38[0]) + (-0xc))));
    if (handle4 == gen_arru32_00571298)
    {
      return;
    }
  }
  if (gt_xadd_0035c804(((GenObj_sg2_c3_0007628c_tmp4 *) ((void *) GT_LOAD_P(GenObj_sg2_c3_0007628c_tmp4, frame.f_38[0]) + (-4))), 0xffffffff) < 1)
  {
    gen_callee_42d816_0038f554(handle4, &frame.f_40);
  }
  return;
}
