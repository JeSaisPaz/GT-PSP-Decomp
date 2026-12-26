/* GT PSP EBOOT 0x00411cbc - leaf helper */
#include "gen_bulk2_3d_r.h"

u32 gen_3d_r_00411cbc(GenVtObj_3d_r_004ccd70 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004baa10);
  return gen_callee_002942d4(object);
}
