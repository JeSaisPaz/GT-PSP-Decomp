/* GT PSP EBOOT 0x00414ce4 - leaf helper */
#include "gen_bulk2_3d_r.h"

u32 gen_3d_r_00414ce4(GenVtObj_3d_r_004ccd70 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cc5c0);
  return gen_callee_00309c70(object);
}
