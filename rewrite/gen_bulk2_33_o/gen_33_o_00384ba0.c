/* GT PSP EBOOT 0x00384ba0 - leaf helper */
#include "gen_bulk2_33_o.h"

void gen_33_o_00384ba0(GenObj_33_o_arg0_8d71ba *object, u32 value2, u32 value3)
{
  gen_callee_00384b64(object, value2, 1);
  object->f_18 = value3;
  GT_STORE_P(object->f_0 , gen_tbl_004b8d30);
  return;
}
