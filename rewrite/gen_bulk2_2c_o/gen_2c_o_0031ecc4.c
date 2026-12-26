/* GT PSP EBOOT 0x0031ecc4 - leaf helper */
#include "gen_bulk2_2c_o.h"

void gen_2c_o_0031ecc4(GenObj_2c_o_arg0_65e62e *object, u32 value2, u32 value3)
{
  gen_callee_0031d9b0(object);
  object->f_8 = value3;
  GT_STORE_P(object->f_0 , gen_tbl_004d55c0);
  object->f_4 = value2;
  return;
}
