/* GT PSP EBOOT 0x00396948 - leaf helper */
#include "r7u_std.h"

void r7u_std_00396948(R7uObj_00396948_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bbe40);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
