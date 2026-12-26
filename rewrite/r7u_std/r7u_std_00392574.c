/* GT PSP EBOOT 0x00392574 - leaf helper */
#include "r7u_std.h"

void r7u_std_00392574(R7uObj_00392574_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb988);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
