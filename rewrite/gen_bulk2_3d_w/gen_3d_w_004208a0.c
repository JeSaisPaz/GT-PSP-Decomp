/* GT PSP EBOOT 0x004208a0 - leaf helper */
#include "gen_bulk2_3d_w.h"

u32 gen_3d_w_004208a0(GenObj_3d_w_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d0580);
  return gen_callee_0027c36c(object);
}
