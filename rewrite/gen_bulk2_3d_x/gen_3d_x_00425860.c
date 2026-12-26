/* GT PSP EBOOT 0x00425860 - leaf helper */
#include "gen_bulk2_3d_x.h"

u32 gen_3d_x_00425860(GenObj_3d_x_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d01c8);
  gen_callee_002579ec(((void *) object) + 8);
  GT_STORE_P(object->f_0 , gen_tbl_004cdf30);
  return gen_callee_002579ec(((void *) object) + 4);
}
