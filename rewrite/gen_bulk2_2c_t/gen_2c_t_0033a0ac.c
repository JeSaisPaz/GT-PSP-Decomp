/* GT PSP EBOOT 0x0033a0ac - leaf helper */
#include "gen_bulk2_2c_t.h"

void gen_2c_t_0033a0ac(GenObj_2c_t_arg0_3ac11a *object, u32 value2, u32 value3)
{
  gen_callee_00332290(object);
  GT_STORE_P(object->f_0 , gen_tbl_004d6980);
  object->f_20 = value2;
  object->f_24 = value3;
  object->f_28 = 0;
  return;
}
