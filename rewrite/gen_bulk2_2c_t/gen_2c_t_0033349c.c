/* GT PSP EBOOT 0x0033349c - leaf helper */
#include "gen_bulk2_2c_t.h"

void gen_2c_t_0033349c(GenObj_2c_t_arg0_5714ac *object, u32 value2, u32 value3)
{
  gen_callee_00332290(object);
  object->f_24 = value3;
  GT_STORE_P(object->f_0 , gen_tbl_004d68b8);
  object->f_20 = value2;
  return;
}
