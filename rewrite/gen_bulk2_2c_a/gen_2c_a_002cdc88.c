/* GT PSP EBOOT 0x002cdc88 - leaf helper */
#include "gen_bulk2_2c_a.h"

void *gen_2c_a_002cdc88(GenObj_2c_a_arg0_3e9a04 *object, void *value2)
{
  GenFrame_002cdc88 frame;
  gen_callee_002cd5fc(object->f_78, frame.f_20, value2);
  return GT_LOAD_FN(GenVfn_002cdc88_1, GT_LOAD_P(GenVt_002cdc88_object, object->f_0)->f_40)(object, frame.f_20);
}
