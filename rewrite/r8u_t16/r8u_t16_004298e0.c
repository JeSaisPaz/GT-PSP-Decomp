/* GT PSP EBOOT 0x004298e0 - leaf helper */
#include "r8u_t16.h"

void r8u_t16_004298e0(GenObj_t16_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d0610);
  gen_callee_00282d24(object);
  gen_callee_00331254(object, 0x14, 4);
  return;
}
