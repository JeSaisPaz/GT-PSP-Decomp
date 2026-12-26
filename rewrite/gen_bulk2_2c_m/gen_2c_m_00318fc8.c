/* GT PSP EBOOT 0x00318fc8 - leaf helper */
#include "gen_bulk2_2c_m.h"

void gen_2c_m_00318fc8(GenObj_2c_m_arg0_d415d4 *object, u32 value2, u32 value3)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d5350);
  gen_callee_00324dcc(((void *) object) + 4);
  object->f_2c = value2;
  object->f_30 = value3;
  object->f_34 = 0;
  return;
}
