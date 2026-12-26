/* GT PSP EBOOT 0x002f0cec - leaf helper */
#include "gen_bulk2_2c_f.h"
#include "../include/gt_fpu.h"

GenObj_2c_f_arg0_5f8e73 *gen_2c_f_002f0cec(GenObj_2c_f_arg0_5f8e73 *object, GenObj_2c_f_arg1_61da99 *object2, u32 value3, u32 value4, u32 value5, float fvalue6)
{
  GenFrame_002f0cec frame;
  u32 result;
  GT_LOAD_FN(GenVfn_002f0cec_1, GT_LOAD_P(GenVt_002f0cec_object2, object2->f_0)->f_c)(frame.f_50, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6);
  gen_callee_0034cd70(frame.f_50);
  result = gt_fpu_bits(GT_LOAD_FN(GenVfn_002f0cec_2, GT_LOAD_P(GenVt_002f0cec_object2, object2->f_0)->f_10)(object2));
  frame.f_6c = frame.f_2c;
  frame.f_70 = frame.f_30;
  frame.f_64 = frame.f_24;
  frame.f_68 = frame.f_28;
  frame.f_5c = frame.f_1c;
  frame.f_60 = frame.f_20;
  frame.f_54 = frame.f_14;
  frame.f_58 = frame.f_18;
  gen_callee_003466a0(gt_fpu_from_bits(result), &frame.f_70);
  gen_callee_003468d4(&frame.f_60, &frame.f_60, &frame.f_70);
  object->f_8 = frame.f_58;
  object->f_4 = frame.f_5c;
  object->f_0 = frame.f_60;
  return object;
}
