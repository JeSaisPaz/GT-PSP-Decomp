/* GT PSP EBOOT 0x00264e00 - leaf helper */
#include "gen_bulk2_26_misc.h"

void gen_26_misc_00264e00(GenObj_26_misc_arg0_75ef31 *object, GenObj_26_misc_arg1_9eba0d *object2)
{
  GT_LOAD_FN(GenVfn_00264e00_1, GT_LOAD_P(GenVt_00264e00_object, object->f_0)->f_108)(object, GT_LOAD_P(void, object2->f_0), *((u32 *) (GT_LOAD_P(void, object2->f_0) + (-0xc))));
  gen_callee_00264d78(object, 10);
  return;
}
