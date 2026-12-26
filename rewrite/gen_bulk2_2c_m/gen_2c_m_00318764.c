/* GT PSP EBOOT 0x00318764 - leaf helper */
#include "gen_bulk2_2c_m.h"

void gen_2c_m_00318764(GenObj_2c_m_arg0_9eba0d *object, u32 value2)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d5340);
  gen_callee_0031868c(object, value2, 0xffffffff, 0xffffffff);
  gen_callee_00330da0(((void *) object) + 4);
  gen_callee2_00360654(object);
  return;
}
