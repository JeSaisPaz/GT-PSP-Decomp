/* GT PSP EBOOT 0x00312c5c - leaf helper */
#include "gen_bulk2_2c_k.h"

u32 gen_2c_k_00312c5c(GenObj_2c_k_arg0_e05c38 *object, GenObj_2c_k_arg1_635591 *value2, u32 value3)
{
  u32 result;
  u32 result2;
  u32 result3;
  result = GT_LOAD_FN(GenVfn_00312c5c_1, GT_LOAD_P(GenVt_00312c5c_object, object->f_0)->f_a0)(object, value2, gt_ptr_from_u32(value3));
  result2 = gen_callee_00313a98(result);
  result3 = GT_LOAD_FN(GenVfn_00312c5c_2, GT_LOAD_P(GenVt_00312c5c_object, object->f_0)->f_b0)(object, result2);
  value2->f_a8 = result3;
  return gen_callee2_00313aa8(result);
}
