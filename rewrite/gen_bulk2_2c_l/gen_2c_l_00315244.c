/* GT PSP EBOOT 0x00315244 - leaf helper */
#include "gen_bulk2_2c_l.h"

void *gen_2c_l_00315244(void *value, GenObj_2c_l_arg1_4357f6 *object2, u32 value3)
{
  GenFrame_00315244 frame;
  GT_LOAD_FN(GenVfn_00315244_1, GT_LOAD_P(GenVt_00315244_object2, object2->f_0)->f_c)(frame.f_20, object2, gt_ptr_from_u32(value3));
  gen_callee2_00314a58(value, frame.f_20);
  gen_callee2_00314a98(frame.f_20);
  return value;
}
