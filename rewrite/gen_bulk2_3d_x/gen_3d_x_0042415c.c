/* GT PSP EBOOT 0x0042415c - leaf helper */
#include "gen_bulk2_3d_x.h"

u32 gen_3d_x_0042415c(GenObj_3d_x_arg0_194eec *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d0108);
  gen_callee_003fc860(((void *) object) + 0xc, object->f_14);
  gen_callee_002579ec(((void *) object) + 8);
  GT_STORE_P(object->f_0 , gen_tbl_004cdf30);
  return gen_callee_002579ec(((void *) object) + 4);
}
