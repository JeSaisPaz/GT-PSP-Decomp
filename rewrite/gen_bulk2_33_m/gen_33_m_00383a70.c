/* GT PSP EBOOT 0x00383a70 - leaf helper */
#include "gen_bulk2_33_m.h"

u32 gen_33_m_00383a70(GenObj_33_m_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004b4bd8);
  gen_callee_002579ec(((void *) object) + 0x18);
  gen_callee_002579ec(((void *) object) + 0x14);
  return gen_callee_002740b0(object);
}
