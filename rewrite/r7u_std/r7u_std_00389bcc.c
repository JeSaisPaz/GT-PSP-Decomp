/* GT PSP EBOOT 0x00389bcc - leaf helper */
#include "r7u_std.h"

void r7u_std_00389bcc(R7uObj_00389bcc_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bac20);
  r7u_callee_00360654(gt_u32_from_ptr(object));
  return;
}
