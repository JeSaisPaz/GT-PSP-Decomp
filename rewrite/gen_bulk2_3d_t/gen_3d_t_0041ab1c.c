/* GT PSP EBOOT 0x0041ab1c - leaf helper */
#include "gen_bulk2_3d_t.h"

u32 gen_3d_t_0041ab1c(GenVtObj_3d_t_004cde98 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004ce2b8);
  gen_callee_002579ec(((void *) object) + 8);
  GT_STORE_P(object->f_0 , gen_tbl_004cdf30);
  return gen_callee_002579ec(((void *) object) + 4);
}
