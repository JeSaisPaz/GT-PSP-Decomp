/* GT PSP EBOOT 0x00405ebc - leaf helper */
#include "gen_bulk2_3d_o.h"

u32 gen_3d_o_00405ebc(GenObj_3d_o_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d0580);
  return gen_callee_0027c36c(object);
}
