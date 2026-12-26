/* GT PSP EBOOT 0x004174d8 - leaf helper */
#include "gen_bulk2_3d_s.h"

u32 gen_3d_s_004174d8(GenVtObj_3d_s_004cde18 *object)
{
  gen_callee_00417474(object);
  GT_STORE_P(object->f_0 , gen_tbl_004cde60);
  return gen_callee_00324dcc(((void *) object) + 0x110);
}
