/* GT PSP EBOOT 0x0030ca40 - leaf helper */
#include "gen_bulk2_2c_j.h"

void gen_2c_j_0030ca40(GenObj_2c_j_arg0_99be88 *object)
{
  if (object->f_a8 != 0)
  {
    gen_callee_0030c6ac(object);
  }
  GT_LOAD_FN(GenVfn_0030ca40_1, GT_LOAD_P(GenVt_0030ca40_object, object->f_0)->f_20)(object);
  return;
}
