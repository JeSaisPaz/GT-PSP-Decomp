/* GT PSP EBOOT 0x00312b1c - leaf helper */
#include "gen_bulk2_2c_k.h"

u32 gen_2c_k_00312b1c(GenObj_2c_k_arg0_aa1415 *object, GenObj_2c_k_arg1_55c1f3 *value2, u32 value3)
{
  u32 result;
  u32 result2;
  result = GT_LOAD_FN(GenVfn_00312b1c_1, GT_LOAD_P(GenVt_00312b1c_object, object->f_0)->f_a0)(object, value2, gt_ptr_from_u32(value3));
  result2 = gen_callee_00313a98(result);
  if (value2->f_7c == 8)
  {
    result2 = GT_LOAD_FN(GenVfn_00312b1c_2, GT_LOAD_P(GenVt_00312b1c_object, object->f_0)->f_b8)(object, result2);
    value2->f_a8 = result2;
  }
  else
  {
    result2 = GT_LOAD_FN(GenVfn_00312b1c_2, GT_LOAD_P(GenVt_00312b1c_object, object->f_0)->f_bc)(object, result2);
    value2->f_a8 = result2;
  }
  return gen_callee2_00313aa8(result);
}
