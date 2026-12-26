/* GT PSP EBOOT 0x00248d1c - leaf helper */
#include "r4u_io.h"

void r4u_io_00248d1c(R4uObj_00248d1c_value *value)
{
  void *handle;
  void *handle2;
  r4u_callee_0032aeb8(r4u_arrs32_004f28f0);
  handle = r4u_callee_0035e344(0x2c);
  r4u_callee_0024ca7c(handle);
  GT_STORE_P(value->f_78 , handle);
  r4u_callee_0024c400(handle);
  handle2 = r4u_callee_0036061c(0x1000);
  GT_STORE_P(value->f_98 , handle2);
  return;
}
