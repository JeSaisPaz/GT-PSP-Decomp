/* GT PSP EBOOT 0x0009fbd0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009fbd0(GenObj_front_08_arg0_39804e *value, GenObj_front_08_arg1_af4f39 *object2, GenObj_front_08_arg2_c4acd0 *object3)
{
  GenFrame_0009fbd0 frame;
  s32 result;
  u32 result2;
  float fvalue;
  result2 = 0;
  if (value->f_18 != 0)
  {
    gen_callee_02d17d_fix1eb958_00138320(value->f_18, &frame.f_20, &frame.f_1c, &frame.f_18, &frame.f_14);
    if (object2 != 0)
    {
      result = gen_callee_1619ef_00145e8c(value->f_18_u32);
      object2->f_0 = (float) result;
      object2->f_4 = gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.f_18));
      object2->f_8 = gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.f_14));
      fvalue = (float) gen_callee_6a9baa_00151334(value->f_18_u32);
      object2->f_c = fvalue;
      object2->f_10 = gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.f_1c));
      fvalue = (float) gen_callee_1d35fe_0015196c(value->f_18_u32);
      object2->f_14 = fvalue;
      fvalue = (float) gen_callee_ad284c_00151960(value->f_18_u32);
      object2->f_18 = fvalue;
      fvalue = (float) gen_callee_d662bf_00151978(value->f_18_u32);
      object2->f_1c = fvalue;
      fvalue = (float) gen_callee_6c1a92_001518c8(value->f_18_u32, 0);
      object2->f_20 = fvalue;
      fvalue = (float) gen_callee_77a257_001519d0(0, value->f_18_u32);
      object2->f_24 = fvalue;
      fvalue = (float) gen_callee_e9a728_001524fc(value->f_18_u32);
      object2->f_28 = fvalue;
      fvalue = (float) gen_callee_0fb9a3_00151984(value->f_18_u32);
      object2->f_2c = fvalue;
    }
    result2 = 1;
    if (object3 != 0)
    {
      object3->f_28 = frame.f_20;
      result2 = gen_callee_956ca5_0015134c(gt_ptr_from_u32(value->f_18_u32));
      object3->f_0 = result2;
      result2 = gen_callee_cc3446_00151540(value->f_18_u32);
      object3->f_4 = result2;
      result2 = gen_callee_bd62b9_001514c8(value->f_18_u32);
      object3->f_8 = result2;
      result2 = gen_callee_fa9310_00151760(gt_ptr_from_u32(value->f_18_u32));
      object3->f_c = result2;
      result2 = gen_callee_b28ace_0015141c(gt_ptr_from_u32(value->f_18_u32));
      object3->f_10 = result2;
      result2 = gen_callee_b38581_0015189c(gt_ptr_from_u32(value->f_18_u32));
      object3->f_14 = result2;
      result2 = gen_callee_541c72_0015187c(gt_ptr_from_u32(value->f_18_u32));
      object3->f_18 = result2;
      result2 = gen_callee_e854b0_00151888(gt_ptr_from_u32(value->f_18_u32));
      object3->f_1c = result2;
      result2 = gen_callee_101f0a_00151894(value->f_18_u32);
      object3->f_20 = result2;
      result2 = gen_callee_28aad9_00151208(gt_ptr_from_u32(value->f_18_u32));
      object3->f_24 = result2;
      result2 = 1;
    }
  }
  return result2;
}
