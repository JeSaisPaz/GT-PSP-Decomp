/* GT PSP EBOOT 0x00314bcc - leaf helper */
#include "gen_bulk2_2c_l.h"

void gen_2c_l_00314bcc(GenObj_2c_l_arg0_5f5451 *value, GenObj_2c_l_arg1_191045 *object2, u32 value3)
{
  if (object2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_00314bcc_1, GT_LOAD_P(GenVt_00314bcc_object2, object2->f_0)->f_1c)(object2, value->f_4, gt_ptr_from_u32(value3));
  return;
}
