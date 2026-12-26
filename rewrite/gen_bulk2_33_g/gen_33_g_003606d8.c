/* GT PSP EBOOT 0x003606d8 - leaf helper */
#include "gen_bulk2_33_g.h"

void gen_33_g_003606d8(GenVtObj_33_g_004d8110 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d8110);
  gen_callee_0035dbc8(((void *) object) + 8);
  GT_STORE_P(object->f_0 , gen_tbl_004d7768);
  gen_callee_00358280(object);
  gen_callee2_00360654(object);
  return;
}
