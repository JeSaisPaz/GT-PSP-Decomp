/* GT PSP EBOOT 0x002f7ab0 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f7ab0(GenObj_2c_g_arg0_57482e *object, float fvalue2)
{
  (void) fvalue2;
  GT_STORE_P(object->f_0 , gen_tbl_004d3738);
  GT_STORE_P(object->f_28 , gen_tbl_004d377c);
  gen_callee_002f6ca4(object);
  GT_STORE_P(object->f_28 , gen_tbl_004bb428);
  gen_callee2_002f702c(object);
  return;
}
