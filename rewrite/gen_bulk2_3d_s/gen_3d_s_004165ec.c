/* GT PSP EBOOT 0x004165ec - leaf helper */
#include "gen_bulk2_3d_s.h"

void gen_3d_s_004165ec(float fvalue, GenObj_3d_s_arg1_c7cafe *object, void *owner)
{
  gen_callee_004165ac(object, owner);
  object->f_10 = fvalue;
  GT_STORE_P(object->f_0 , gen_tbl_004cdd58);
  return;
}
