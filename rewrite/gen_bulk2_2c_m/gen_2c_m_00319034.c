/* GT PSP EBOOT 0x00319034 - leaf helper */
#include "gen_bulk2_2c_m.h"

u32 gen_2c_m_00319034(GenObj_2c_m_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d5350);
  return gen_callee_00324dc4(((void *) object) + 4);
}
