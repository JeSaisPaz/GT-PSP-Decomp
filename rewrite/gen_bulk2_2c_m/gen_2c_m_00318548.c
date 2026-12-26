/* GT PSP EBOOT 0x00318548 - leaf helper */
#include "gen_bulk2_2c_m.h"

void gen_2c_m_00318548(GenObj_2c_m_arg0_f7e1fd *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d5340);
  gen_callee_00330da8(((void *) object) + 4);
  object->f_18 = 0;
  object->f_10 = 0;
  object->f_14 = 0;
  return;
}
