/* GT PSP EBOOT 0x00383724 - leaf helper */
#include "gen_bulk2_33_m.h"

u32 gen_33_m_00383724(GenObj_33_m_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004b4bd8);
  gen_callee_002579ec(((void *) object) + 0x18);
  gen_callee_002579ec(((void *) object) + 0x14);
  gen_callee_002740b0(object);
  return gen_callee_00257c54(object, 0x1c, 4);
}
