/* GT PSP EBOOT 0x0039161c - leaf helper */
#include "r7u_std.h"

void r7u_std_0039161c(R7uObj_0039161c_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb7c0);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
