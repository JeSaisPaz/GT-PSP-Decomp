/* GT PSP EBOOT 0x0025d2c0 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_0025d2c0(R4uObj_0025d2c0_object *object)
{
  GT_STORE_P(object->f_0 , r4u_tbl_004ce468);
  r4u_callee2_0041b510(((void *) object) + 0x18);
  r4u_callee2_002579ec(((void *) object) + 0x14);
  r4u_callee_002740b0(object);
  r4u_callee_00331254(object, 0x20, 4);
  return;
}
