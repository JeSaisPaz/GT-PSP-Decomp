/* GT PSP EBOOT 0x002203fc - leaf helper */
#include "gen_sg2_c5.h"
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

void gen_sg2_c5_002203fc(u32 *object, s32 value2, s32 value3)
{
  GenFrame_002203fc frame;
  u32 result;
  void *handle;
  if (1 < value2)
  {
    gen_callee_ec58b1_00268410(&frame.f_30, value3);
    gen_callee_ec58b1_00268410(frame.f_2c, value3 + 4);
    result = gen_callee_7cb187_002b79e8(0);
    if (GT_LOAD_P(GenObj_sg2_c5_002203fc_obj1, frame.f_30) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6cd8);
    }
    GT_LOAD_FN(GenVfn_002203fc_1, GT_LOAD_P(GenVt_002203fc_obj1, ((GenObj_sg2_c5_002203fc_obj1 *) GT_LOAD_P(GenObj_sg2_c5_002203fc_obj1, frame.f_30))->f_0)->f_c)(&frame.f_34, GT_LOAD_P(GenObj_sg2_c5_002203fc_obj1, frame.f_30));
    handle = GT_LOAD_P(u8, frame.f_34);
    if (GT_LOAD_P(GenObj_sg2_c5_002203fc_obj2, frame.f_2c[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6cd8);
    }
    GT_LOAD_FN(GenVfn_002203fc_1, GT_LOAD_P(GenVt_002203fc_obj2, ((GenObj_sg2_c5_002203fc_obj2 *) GT_LOAD_P(GenObj_sg2_c5_002203fc_obj2, frame.f_2c[0]))->f_0)->f_c)(&frame.f_38, GT_LOAD_P(GenObj_sg2_c5_002203fc_obj2, frame.f_2c[0]));
    result = gen_callee_4708c8_002b7ae0(result, handle, GT_LOAD_P(u8, frame.f_38));
    if (((GT_LOAD_P(u8, frame.f_38) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_38) + (-4), 0xffffffff) < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_38) + (-0xc), frame.f_3f);
    }
    if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff) < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), &frame.f_40);
    }
    gen_callee_7fbf53_00293a6c(&frame.f_3c, result);
    if (object != (&frame.f_3c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_3c);
    }
    gen_callee_3403e7_002579ec(&frame.f_3c);
    gen_callee_3403e7_002579ec(frame.f_2c);
    gen_callee_3403e7_002579ec(&frame.f_30);
  }
  return;
}
