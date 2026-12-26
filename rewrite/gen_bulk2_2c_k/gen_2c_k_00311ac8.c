/* GT PSP EBOOT 0x00311ac8 - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_00311ac8(u32 value, GenObj_2c_k_arg1_625e86 *object2)
{
  (void) value;
  gen_callee_0030aa58(object2);
  if (object2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_00311ac8_1, GT_LOAD_P(GenVt_00311ac8_object2, object2->f_0)->f_4)(object2);
  return;
}
