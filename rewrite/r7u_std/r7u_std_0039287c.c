/* GT PSP EBOOT 0x0039287c - leaf helper */
#include "r7u_std.h"

void r7u_std_0039287c(R7uObj_0039287c_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb9e0);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
