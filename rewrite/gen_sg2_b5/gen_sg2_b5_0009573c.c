/* GT PSP EBOOT 0x0009573c - leaf helper */
#include "gen_sg2_b5.h"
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

void gen_sg2_b5_0009573c(GenObj_sg2_b5_arg0_74aa96 *value, void *value2)
{
  GenFrame_0009573c frame;
  u32 result;
  u32 result2;
  s32 result3;
  s32 offset;
  s32 offset2;
  s32 offset3;
  s32 offset4;
  float fvalue;
  float fvalue2;
  float fvalue3;
  if (value->f_b84 != 0)
  {
    result = gen_callee_e36c88_002ee924(value2);
    result2 = gen_callee_addfb6_002ee834(value2);
    frame.f_50 = gen_callee_658dcd_002ee840(value2);
    gen_callee_7318de_002ee84c(value2, 0);
    gen_callee_d94530_002ee858(value2, 0);
    gen_callee_4f5ec6_00352a00(1);
    gen_callee_7e56f7_003527f4(frame.f_90);
    fvalue = 0.12f;
    fvalue3 = GenMulF(GenDivF(GenMulF(frame.f_90[0], 1.7777778f), frame.f_7c), 0.35f);
    gen_callee_12d073_fix7319d2_003511d0(&frame.f_e0, &frame.f_dc, &frame.f_d8, &frame.f_d4);
    fvalue2 = GenDivF(fvalue, fvalue3);
    offset4 = frame.f_e0 + gt_fpu_trunc_w(GenMulF(fvalue3, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.f_d8))));
    offset3 = gt_fpu_trunc_w(GenMulF(GenAddF(GenMulF(fvalue3, -0.5f), 0.5f), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.f_d8)))) + frame.f_e0;
    offset = frame.f_dc + gt_fpu_trunc_w(GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.f_d4)), fvalue));
    offset2 = gt_fpu_trunc_w(GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.f_d4)), 0.0f)) + frame.f_dc;
    gen_callee_ce9c1a_00354a54(offset3, offset2, offset4, offset);
    gen_callee_1dbdbc_00354978(offset3, offset2, offset4, offset);
    offset = offset2 + offset;
    gen_callee_e95349_003522e0(GenMulF(fvalue2, 2.5f), 2.5f, 1.0f);
    gen_callee_2c1378_003500e0(GenBitsF32((u32) 0x3dac0831));
    gen_callee_4f5ec6_00352a00(0);
    gen_callee_afed89_003547f8(1);
    gen_callee_7e56f7_003527f4(frame.f_d0);
    gen_callee_1627d0_00352510();
    gen_callee_8b0b1e_003522e0(1.0f, 1.0f, -1.0f);
    gen_callee_5999a8_003526bc(frame.f_d0);
    gen_callee_3ae744_002ee930(value2, 2);
    gen_callee_f31932_00354218(4);
    GT_LOAD_FN(GenVfn_0009573c_1, GT_LOAD_P(GenVt_0009573c_obj1, ((GenObj_sg2_b5_0009573c_obj1 *) GT_LOAD_P(void, value->f_b84_ptr))->f_0)->f_0)(GT_LOAD_P(void, value->f_b84_ptr), value2);
    gen_callee_afed89_003547f8(0);
    gen_callee_99b314_00354874(0x70);
    gen_callee_c511eb_00354a74(1);
    gen_callee_1d7dd5_003541bc(0);
    gen_callee_f31932_00354218(4);
    gen_callee_1d7dd5_003541bc(GenBitsF32((u32) 0x3f800000));
    gen_callee_2c1378_003500e0(GenBitsF32((u32) 0x3f800000));
    gen_callee_05a6bd_00354a54(frame.f_e0, frame.f_dc, gt_fpu_bits(frame.f_d8), gt_fpu_bits(frame.f_d4));
    gen_callee_c38f93_00354978(frame.f_e0, frame.f_dc, gt_fpu_bits(frame.f_d8), gt_fpu_bits(frame.f_d4));
    gen_callee_a626bd_002f7f3c();
    gen_callee_b34635_00350fb8(2);
    gen_callee_a48e54_00356838(0.0f, 0.0f, 0.0f, 1.0f);
    gen_callee_63173d_0035147c(offset3, offset, offset3, offset2);
    result3 = (offset3 + offset4) + (-1);
    gen_callee_63173d_0035147c(result3, offset, result3, offset2);
    gen_callee_63173d_0035147c(offset3, offset + (-1), offset3 + offset4, offset + (-1));
    gen_callee_3ae744_002ee930(value2, result);
    gen_callee_7318de_002ee84c(value2, result2);
    gen_callee_d94530_002ee858(value2, frame.f_50);
    gen_callee_18d012_002ee864(value2);
  }
  return;
}
