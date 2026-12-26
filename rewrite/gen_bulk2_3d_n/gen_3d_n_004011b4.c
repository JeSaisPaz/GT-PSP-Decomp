/* GT PSP EBOOT 0x004011b4 - leaf helper */
#include "gen_bulk2_3d_n.h"

u32 gen_3d_n_004011b4(GenObj_3d_n_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004c9bb8);
  return gen_callee_002942d4(object);
}
