/* GT PSP EBOOT 0x0006c8e8 - leaf helper */
#include "gen_sg2_c2.h"
#include "../include/gt_fpu.h"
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

void gen_sg2_c2_0006c8e8(GenObj_sg2_c2_arg0_6d8425 *value, void *value2, u32 value3_word, GenObj_sg2_c2_arg3_c76783 *object4, GenObj_sg2_c2_arg4_5f8e73 *object5)
{
  u8 value3 = (u8) value3_word;
  GenFrame_0006c8e8 frame;
  u32 result;
  void *cursor;
  u32 *handle;
  if (value2 == 0)
  {
    GT_STORE_P(frame.f_2c[0] , gen_arru8_005712a4);
    gen_callee_2eff7a_003918a8(frame.f_2c, (GenObj_sg2_c2_GenObjNest_0006c8e8_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0006c8e8_1, value->f_c)) + 0x88));
    handle = (void *) (((u8 *) GT_LOAD_P(u8, frame.f_2c[0])) + (-0xc));
    if ((handle != gen_arru32_00571298) && ((gt_xadd_0035c804((u8 *) (((u8 *) GT_LOAD_P(u8, frame.f_2c[0])) + (-4)), 0xffffffff) < 1)))
    {
      gen_callee_42d816_0038f554(handle, frame.f_30);
    }
  }
  else
  {
    cursor = GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0006c8e8_1, value->f_c);
    result = gen_callee_0fe562_00331f60(value2);
    gen_callee_236091_003905c4(cursor + 0x88, value2, result);
    GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0006c8e8_1, value->f_c)->f_8c = value3;
    gen_callee_ca6122_0034a648((GenObj_sg2_c2_GenObjNest_0006c8e8_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0006c8e8_1, value->f_c)) + 0x40));
    if (object5 != 0)
    {
      gen_callee_418c38_0034b174(gt_fpu_from_bits(object5->f_4), (GenObj_sg2_c2_GenObjNest_0006c8e8_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0006c8e8_1, value->f_c)) + 0x40));
      gen_callee_67d054_0034b47c(gt_fpu_from_bits(object5->f_8), (GenObj_sg2_c2_GenObjNest_0006c8e8_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0006c8e8_1, value->f_c)) + 0x40));
      gen_callee_a2c7af_0034b2e4(gt_fpu_from_bits(object5->f_0), (GenObj_sg2_c2_GenObjNest_0006c8e8_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0006c8e8_1, value->f_c)) + 0x40));
    }
    if (object4 != 0)
    {
      GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0006c8e8_1, value->f_c)->f_70_u32 = gt_fpu_bits(object4->f_0);
      GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0006c8e8_1, value->f_c)->f_74_u32 = gt_fpu_bits(object4->f_4);
      GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0006c8e8_1, value->f_c)->f_78_u32 = gt_fpu_bits(object4->f_8);
    }
  }
  return;
}
