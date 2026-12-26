/* GT PSP EBOOT 0x004007c8 - leaf helper */
#include "gen_bulk2_3d_n.h"

u32 gen_3d_n_004007c8(GenObj_3d_n_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004ba980);
  return gen_callee_002942d4(object);
}
