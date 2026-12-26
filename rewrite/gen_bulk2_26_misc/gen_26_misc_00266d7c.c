/* GT PSP EBOOT 0x00266d7c - leaf helper */
#include "gen_bulk2_26_misc.h"

u32 gen_26_misc_00266d7c(GenObj_26_misc_arg0_4a175a *object, void *value2)
{
  GT_LOAD_FN(GenVfn_00266d7c_1, GT_LOAD_P(GenVt_00266d7c_object, object->f_0)->f_11c)(object, value2);
  gen_callee2_003815e0(((void *) object) + 0x1c, value2);
  object->f_18 = 1;
  object->f_14 = 0;
  return 1;
}
