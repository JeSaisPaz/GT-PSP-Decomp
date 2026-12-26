/* GT PSP EBOOT 0x00391650 - leaf helper */
#include "r7u_std.h"

void r7u_std_00391650(R7uObj_00391650_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb828);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
