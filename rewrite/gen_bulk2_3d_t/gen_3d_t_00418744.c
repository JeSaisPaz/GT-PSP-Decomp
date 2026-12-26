/* GT PSP EBOOT 0x00418744 - leaf helper */
#include "gen_bulk2_3d_t.h"

u32 gen_3d_t_00418744(GenVtObj_3d_t_004cde98 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d0580);
  return gen_callee_0027c36c(object);
}
