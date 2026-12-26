/* GT PSP EBOOT 0x00333314 - leaf helper */
#include "gen_bulk2_2c_t.h"

void gen_2c_t_00333314(GenObj_2c_t_arg0_25dbbf *object, u32 value2)
{
  gen_callee_00332290(object);
  object->f_20 = value2;
  GT_STORE_P(object->f_0 , gen_tbl_004d6898);
  return;
}
