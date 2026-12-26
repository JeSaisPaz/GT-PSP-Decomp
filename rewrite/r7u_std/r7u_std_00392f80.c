/* GT PSP EBOOT 0x00392f80 - leaf helper */
#include "r7u_std.h"

void r7u_std_00392f80(R7uObj_00392f80_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bba78);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
