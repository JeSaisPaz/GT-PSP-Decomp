/* GT PSP EBOOT 0x00284f54 - leaf helper */
#include "gen_bulk2_26_d.h"

void gen_26_d_00284f54(GenObj_26_d_arg0_0d52e2 *object, u32 value2)
{
  GT_LOAD_FN(GenVfn_00284f54_1, GT_LOAD_P(GenVt_00284f54_object, object->f_0)->f_120)(object);
  gen_callee_003085c0(((void *) object) + 0x20, 0, value2, 0);
  if ((object->f_18 & 1U) != 0)
  {
    object->f_13c = 0;
    object->f_140 = 0;
  }
  return;
}
