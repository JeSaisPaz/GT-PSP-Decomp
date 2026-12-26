/* GT PSP EBOOT 0x002f0b1c - leaf helper */
#include "gen_bulk2_2c_f.h"

float gen_2c_f_002f0b1c(GenObj_2c_f_arg0_bc1c0b *object)
{
  GenFrame_002f0b1c frame;
  GT_LOAD_FN(GenVfn_002f0b1c_1, GT_LOAD_P(GenVt_002f0b1c_object, object->f_0)->f_8)(frame.f_50, object);
  return gen_callee_002f0b0c(frame.f_50);
}
