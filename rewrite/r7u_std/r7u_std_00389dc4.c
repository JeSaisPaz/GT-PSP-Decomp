/* GT PSP EBOOT 0x00389dc4 - leaf helper */
#include "r7u_std.h"

void r7u_std_00389dc4(R7uObj_00389dc4_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bad80);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
