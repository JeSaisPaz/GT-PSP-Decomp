/* GT PSP EBOOT 0x0041abac - leaf helper */
#include "gen_bulk2_3d_t.h"

u32 gen_3d_t_0041abac(GenVtObj_3d_t_004cde98 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004baa10);
  return gen_callee_002942d4(object);
}
