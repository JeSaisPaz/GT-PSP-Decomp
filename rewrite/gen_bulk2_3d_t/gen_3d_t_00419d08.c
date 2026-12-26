/* GT PSP EBOOT 0x00419d08 - leaf helper */
#include "gen_bulk2_3d_t.h"

u32 gen_3d_t_00419d08(GenVtObj_3d_t_004cde98 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cdf18);
  gen_callee_002579ec(((void *) object) + 8);
  GT_STORE_P(object->f_0 , gen_tbl_004cdf30);
  return gen_callee_002579ec(((void *) object) + 4);
}
