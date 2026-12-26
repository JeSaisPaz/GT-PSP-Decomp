/* GT PSP EBOOT 0x00383440 - leaf helper */
#include "gen_bulk2_33_m.h"

u32 gen_33_m_00383440(GenObj_33_m_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004b4400);
  gen_callee_002579ec(((void *) object) + 0x38);
  GT_STORE_P(object->f_0 , gen_tbl_004b3440);
  return gen_callee2_002794e4(object);
}
