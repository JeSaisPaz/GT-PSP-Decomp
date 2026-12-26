/* GT PSP EBOOT 0x00314c78 - leaf helper */
#include "gen_bulk2_2c_l.h"

u32 gen_2c_l_00314c78(GenObj_2c_l_arg0_5f5451 *value, GenObj_2c_l_arg1_0909b2 *object2)
{
  u32 result;
  if (object2 == 0)
  {
    return 0;
  }
  result = GT_LOAD_FN(GenVfn_00314c78_1, GT_LOAD_P(GenVt_00314c78_object2, object2->f_0)->f_18)(object2, value->f_4);
  return result;
}
