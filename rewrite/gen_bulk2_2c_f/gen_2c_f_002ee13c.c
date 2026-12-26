/* GT PSP EBOOT 0x002ee13c - leaf helper */
#include "gen_bulk2_2c_f.h"
#include "../include/gt_fpu.h"

void gen_2c_f_002ee13c(GenObj_2c_f_arg0_15ccf8 *object, void *value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  GenFrame_002ee13c frame;
  u32 result;
  GT_LOAD_FN(GenVfn_002ee13c_1, GT_LOAD_P(GenVt_002ee13c_object, object->f_0)->f_10)(object, frame.f_20, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, fvalue8);
  result = gt_fpu_bits(gen_callee_002ee758(value2, frame.f_20));
  gen_callee_002ee978(gt_fpu_from_bits(result), value2, object);
  return;
}
