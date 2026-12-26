/* GT PSP EBOOT 0x00312824 - leaf helper */
#include "gen_bulk2_2c_k.h"

u32 gen_2c_k_00312824(GenObj_2c_k_arg0_50aa99 *object, GenObj_2c_k_arg1_55c1f3 *value2, u32 value3)
{
  u32 result;
  u32 result2;
  result = GT_LOAD_FN(GenVfn_00312824_1, GT_LOAD_P(GenVt_00312824_object, object->f_0)->f_a0)(object, value2, gt_ptr_from_u32(value3));
  result2 = gen_callee_00313a98(result);
  if (value2->f_7c == 10)
  {
    result2 = GT_LOAD_FN(GenVfn_00312824_2, GT_LOAD_P(GenVt_00312824_object, object->f_0)->f_c0)(object, result2);
    value2->f_a8 = result2;
  }
  else
  {
    result2 = GT_LOAD_FN(GenVfn_00312824_2, GT_LOAD_P(GenVt_00312824_object, object->f_0)->f_c4)(object, result2);
    value2->f_a8 = result2;
  }
  return gen_callee2_00313aa8(result);
}
