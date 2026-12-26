/* GT PSP EBOOT 0x0038ac54 - leaf helper */
#include "r7u_std.h"

void r7u_std_0038ac54(R7uObj_0038ac54_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb488);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
