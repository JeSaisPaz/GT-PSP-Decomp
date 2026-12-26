/* GT PSP EBOOT 0x0031cd10 - leaf helper */
#include "gen_bulk2_2c_o.h"

void gen_2c_o_0031cd10(GenObj_2c_o_arg0_b3c8ab *object, u32 value2)
{
  gen_callee_0031ec04(object);
  GT_STORE_P(object->f_8 , gen_tbl_0048f76c);
  GT_STORE_P(object->f_0 , gen_tbl_004d54f8);
  object->f_c = value2;
  return;
}
