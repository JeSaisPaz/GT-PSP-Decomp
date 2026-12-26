/* GT PSP EBOOT 0x00339fd0 - leaf helper */
#include "gen_bulk2_2c_t.h"

void gen_2c_t_00339fd0(GenObj_2c_t_arg0_238614 *object, u32 value2, u32 value3, u32 value4)
{
  gen_callee_0033a0ac(object, value3, value4);
  object->f_2c = value2;
  GT_STORE_P(object->f_0 , gen_tbl_004d6960);
  return;
}
