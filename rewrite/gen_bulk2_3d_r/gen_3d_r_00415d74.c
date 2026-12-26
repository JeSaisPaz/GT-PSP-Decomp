/* GT PSP EBOOT 0x00415d74 - leaf helper */
#include "gen_bulk2_3d_r.h"

void *gen_3d_r_00415d74(GenVtObj_3d_r_004ccd70 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cce48);
  return gen_callee_0031a0ec(object);
}
