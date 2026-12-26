/* GT PSP EBOOT 0x00408098 - leaf helper */
#include "gen_bulk2_3d_p.h"

u32 gen_3d_p_00408098(GenObj_3d_p_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004ba980);
  return gen_callee_002942d4(object);
}
