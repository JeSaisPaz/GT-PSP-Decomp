/* GT PSP EBOOT 0x00150e5c - leaf helper */
#include "g2x_extra.h"
float gen_g2x_extra_00150e5c(Arg0Object_60f6f3 *value)
{
  return GenMulF(GenSubF(GT_LOAD_P(LocalView_g2x_extra_NestedView_00150e5c_1, value->ptr_8)->f32_77c, gen_fdata_004ef404), gen_fdata_004ef400);
}
