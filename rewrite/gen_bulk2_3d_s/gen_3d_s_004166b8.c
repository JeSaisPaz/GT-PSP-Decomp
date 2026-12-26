/* GT PSP EBOOT 0x004166b8 - leaf helper */
#include "gen_bulk2_3d_s.h"

u32 gen_3d_s_004166b8(GenVtObj_3d_s_004cde18 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cdd58);
  return gen_callee_004165dc(object);
}
