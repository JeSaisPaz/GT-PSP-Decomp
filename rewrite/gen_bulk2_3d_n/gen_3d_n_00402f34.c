/* GT PSP EBOOT 0x00402f34 - leaf helper */
#include "gen_bulk2_3d_n.h"

u32 gen_3d_n_00402f34(GenObj_3d_n_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004baa10);
  return gen_callee_002942d4(object);
}
