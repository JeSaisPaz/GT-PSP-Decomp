/* GT PSP EBOOT 0x0038abd4 - leaf helper */
#include "r7u_std.h"

void r7u_std_0038abd4(R7uObj_0038abd4_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb4a0);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
