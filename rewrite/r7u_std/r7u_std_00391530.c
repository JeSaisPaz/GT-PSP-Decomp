/* GT PSP EBOOT 0x00391530 - leaf helper */
#include "r7u_std.h"

void r7u_std_00391530(R7uObj_00391530_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb7c0);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
