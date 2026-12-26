/* GT PSP EBOOT 0x00396bc0 - leaf helper */
#include "r7u_std.h"

void r7u_std_00396bc0(R7uObj_00396bc0_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bbeb0);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
