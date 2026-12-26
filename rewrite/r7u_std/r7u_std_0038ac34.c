/* GT PSP EBOOT 0x0038ac34 - leaf helper */
#include "r7u_std.h"

void r7u_std_0038ac34(R7uObj_0038ac34_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb5b0);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
