/* GT PSP EBOOT 0x002f0cbc - leaf helper */
#include "gen_bulk2_2c_f.h"

float gen_2c_f_002f0cbc(GenObj_2c_f_arg0_426419 *object)
{
  GenFrame_002f0cbc frame;
  GT_LOAD_FN(GenVfn_002f0cbc_1, GT_LOAD_P(GenVt_002f0cbc_object, object->f_0)->f_8)(frame.f_50, object);
  return gen_callee_002f0930(frame.f_50);
}
