/* GT PSP EBOOT 0x00360f08 - leaf helper */
#include "gen_bulk2_33_g.h"

void gen_33_g_00360f08(GenVtObj_33_g_004d8170 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d8170);
  gen_callee_0035dbc8(((void *) object) + 8);
  if ((object->f_c != '\0') && (object->f_18 != 0))
  {
    gen_callee_0035dfc0(object->f_18);
  }
  gen_callee_00358280(object);
  gen_callee2_00360654(object);
  return;
}
