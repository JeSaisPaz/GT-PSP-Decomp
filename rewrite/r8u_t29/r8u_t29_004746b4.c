/* GT PSP EBOOT 0x004746b4 - leaf helper */
#include "r8u_t29.h"

void r8u_t29_004746b4(GenObj_t29_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d8298);
  gen_callee2_00474130(object);
  gen_callee_0035d674(((void *) object) + 0x24);
  GT_STORE_P(object->f_0 , gen_tbl_004d7df0);
  gen_callee_0035934c(((void *) object) + 0x1c);
  return;
}
