/* GT PSP EBOOT 0x0040bdb0 - leaf helper */
#include "gen_bulk2_3d_p.h"

u32 gen_3d_p_0040bdb0(GenObj_3d_p_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d0580);
  return gen_callee_0027c36c(object);
}
