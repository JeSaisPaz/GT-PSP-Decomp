/* GT PSP EBOOT 0x0042c6d0 - leaf helper */
#include "r8u_t16.h"

void r8u_t16_0042c6d0(GenObj_t16_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004b3440);
  gen_callee_002794e4(object);
  gen_callee_00331254(object, 0x38, 4);
  return;
}
