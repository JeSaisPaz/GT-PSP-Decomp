/* GT PSP EBOOT 0x00284da4 - leaf helper */
#include "gen_bulk2_26_d.h"

void gen_26_d_00284da4(GenObj_26_d_arg0_c9c9c9 *object)
{
  GT_LOAD_FN(GenVfn_00284da4_1, GT_LOAD_P(GenVt_00284da4_object, object->f_0)->f_120)(object);
  gen_callee_00308778(((void *) object) + 0x20);
  object->f_14 = 2;
  object->f_140 = 0;
  object->f_13c = 0;
  return;
}
