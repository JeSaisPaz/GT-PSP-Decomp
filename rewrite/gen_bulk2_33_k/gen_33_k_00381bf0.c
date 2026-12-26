/* GT PSP EBOOT 0x00381bf0 - leaf helper */
#include "gen_bulk2_33_k.h"

u32 gen_33_k_00381bf0(GenObj_33_k_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004b2b88);
  gen_callee_00265d68(((void *) object) + 0x14);
  gen_callee_002740b0(object);
  return gen_callee_00257c54(object, 0x18, 4);
}
